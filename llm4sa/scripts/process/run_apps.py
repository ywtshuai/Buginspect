#!/usr/bin/env python3
# -*- coding: UTF-8 -*-
import argparse
import getopt
import json
import logging
import os
import re
import shutil
import sys
import subprocess as sp
import time
import xml.etree.ElementTree
from datetime import datetime
from typing import List
from glob import glob
from multiprocessing import cpu_count
import xml.etree.ElementTree as ET
from plist.plist import Plist
import xlsxwriter
import pandas as pd


CPPCHECK_OPTS = "--library=posix --platform=unix64 --enable=warning --xml -j {}".format(
    cpu_count())
INFER_OPTS = "--keep-going --biabduction --bufferoverrun --liveness --quandary --siof --uninit"
CSA_OPTS = "-plist"

CPPCHECK_CHECK_LIST = [
    'arrayIndexOutOfBounds', 'bufferAccessOutOfBounds',
    'arrayIndexOutOfBoundsCond',
    'zerodiv', 'memleak', 'memleakOnRealloc',
    'uninitvar', 'uninitdata', 'uninitStructMember', 'legacyUninitvar'
    'nullPointer', 'negativeArraySize'
]
INFER_CHECK_LIST = [
    'BUFFER_OVERRUN_L1', 'BUFFER_OVERRUN_L2', 'BUFFER_OVERRUN_L3',
    'BUFFER_OVERRUN_L4', 'BUFFER_OVERRUN_L5', 'BUFFER_OVERRUN_S2',
    'BUFFER_OVERRUN_U5', 'DIVIDE_BY_ZERO', 'MEMORY_LEAK_C', 'MEMORY_LEAK_CPP',
    'USE_AFTER_FREE', 'USE_AFTER_FREE_LATENT', 'UNINITIALIZED_VALUE',
    'PULSE_UNINITIALIZED_VALUE', 'NULLPTR_DEREFERENCE', 'NULL_DEREFERENCE',
    'EMPTY_VECTOR_ACCESS'
]
CSA_CHECK_LIST = [
    'core.DivideZero', 'cplusplus.NewDeleteLeaks', 'unix.Malloc',
    'cplusplus.NewDelete', 'core.uninitialized.ArraySubscript',
    'core.uninitialized.Assign', 'core.uninitialized.Branch',
    'core.uninitialized.UndefReturn',
    'core.uninitialized.CapturedBlockVariable', 'core.CallAndMessage',
    'core.NullDereference', 'core.UndefinedBinaryOperatorResult'
]
CPPCHECK_TYPED_CHECK_DICT = {"BOF": ['arrayIndexOutOfBounds', 'bufferAccessOutOfBounds', 'arrayIndexOutOfBoundsCond'],
                             "DBZ": ['zerodiv'],
                             "ML": ['memleak', 'memleakOnRealloc'],
                             "UVA": ['uninitvar', 'uninitdata', 'uninitStructMember', 'legacyUninitvar'],
                             "NPD": ['nullPointer'],
                             "UB": ['negativeArraySize']}
INFER_TYPED_CHECK_DICT = {"BOF": ['BUFFER_OVERRUN_L1', 'BUFFER_OVERRUN_L2', 'BUFFER_OVERRUN_L3',
                                  'BUFFER_OVERRUN_L4', 'BUFFER_OVERRUN_L5', 'BUFFER_OVERRUN_S2',
                                  'BUFFER_OVERRUN_U5'],
                          "DBZ": ['DIVIDE_BY_ZERO'],
                          "ML": ['MEMORY_LEAK_C', 'MEMORY_LEAK_CPP'],
                          "UVA": ['PULSE_UNINITIALIZED_VALUE', 'UNINITIALIZED_VALUE', 'PULSE_UNINITIALIZED_VALUE'],
                          "NPD": ['NULLPTR_DEREFERENCE', 'NULL_DEREFERENCE'],
                          "UB": ['EMPTY_VECTOR_ACCESS']}
CSA_TYPED_CHECK_DICT = {"BOF": [],
                        "DBZ": ['core.DivideZero'],
                        "ML": ['cplusplus.NewDeleteLeaks', 'unix.Malloc', 'cplusplus.NewDelete'],
                        "UVA": ['core.uninitialized.Assign', 'core.uninitialized.Branch',
                                'core.uninitialized.UndefReturn', 'core.uninitialized.CapturedBlockVariable'],
                        "NPD": ['core.NullDereference'],
                        "UB": ['core.UndefinedBinaryOperatorResult']}

def parse_args(argv: List[str]) -> argparse.Namespace:
    # parse the command-line arguments using the 'getopt' module.
    try:
        opts, args = getopt.getopt(argv[1:], "f:o:e:c:",
                                   ["project=", "output", "excel", "collect"])
    except getopt.GetoptError as err:
        print("Error: %s" % err)
        sys.exit(1)

    app_folder = ""
    output_folder = str(datetime.now().strftime('%Y%m%d-%H%M%S'))
    excel_file = "report.xlsx"
    collect_data_only = False

    # process the options list into elements of a list
    # parse command line arguments
    for opt, arg in opts:
        cur_dir = os.getcwd()
        if opt in ("-f", "--apps-folder"):
            app_folder = arg if os.path.isabs(arg) else \
                os.path.join(os.path.dirname(__file__), os.path.realpath(arg))
        if opt in ("-o", "--output-folder"):
            output_folder = arg if os.path.isabs(arg) else \
                os.path.join(os.path.dirname(__file__), os.path.realpath(arg))
        if opt in ("-e", "--export-excel"):
            excel_file = arg if os.path.isabs(arg) else \
                os.path.join(os.path.dirname(__file__), os.path.realpath(arg))
        if opt in ("-c", "--collect-only"):
            collect_data_only = True

    # check if the application folder is specified
    if app_folder == "":
        print("Error: -f is not specified, or the string not specified")
        sys.exit(2)

    return app_folder, output_folder, excel_file, collect_data_only


def make_line_number_statistic(app_src_folder):
    try:
        detect, err = sp.Popen(["cloc", "."], stdout=sp.PIPE, cwd=app_src_folder).communicate()

        files_number = 0
        code_lines = 0

        # read lines
        for byte_line in detect.splitlines():
            line = byte_line.decode("utf-8")
            if line.startswith('C ') or line.startswith(
                    'C/C++ Header') or line.startswith('C++'):
                numbers = re.findall(r'(\d+)', line)
                files_number += int(numbers[0])
                code_lines += int(numbers[1]) + int(numbers[2]) + int(
                    numbers[3])
        # print("%d %d" % (files_number, code_lines))
        return files_number, code_lines
    except sp.CalledProcessError as err:
        logging.warning("Make line number statistic failed: %s", err)


def clean_src_dir(app_src_folder):
    if os.path.exists(app_src_folder):
        sp.run(f"make clean", shell=True, check=True, capture_output=True, cwd=app_src_folder)


def run_cppcheck(app, app_src_folder, output_folder, timeout):
    clean_src_dir(app_src_folder)

    cppcheck_output_file = os.path.join(output_folder, f"cppcheck-{app}-error.xml")
    sp.run(f"cppcheck . {CPPCHECK_OPTS} --output-file={cppcheck_output_file}",
           shell=True, check=True, capture_output=True, cwd=app_src_folder, timeout=timeout)


def run_infer(app, app_src_folder, output_folder, timeout):
    clean_src_dir(app_src_folder)

    infer_output_folder = os.path.join(output_folder, f"infer-{app}")
    sp.run(f"infer {INFER_OPTS} -o {infer_output_folder} run -- make -j {cpu_count()}",
           shell=True, check=True, capture_output=True, cwd=app_src_folder, timeout=timeout)
    infer_report_file = os.path.join(infer_output_folder, "report.json")

    if os.path.exists(infer_report_file):
        shutil.copy(infer_report_file, os.path.join(output_folder, f"infer-{app}.json"))
    shutil.rmtree(infer_output_folder)


def run_csa(app, app_src_folder, output_folder, timeout=30):
    clean_src_dir(app_src_folder)

    csa_output_folder = os.path.join(output_folder, f"csa-{app}")
    sp.run(f"scan-build {CSA_OPTS} -o {csa_output_folder} make -j {cpu_count()}",
        shell=True, check=True, capture_output=True, cwd=app_src_folder, timeout=timeout)


def collect_cppcheck_results(app, output_folder):
    cppcheck_result_file = os.path.join(output_folder, f"cppcheck-{app}-error.xml")
    cppcheck_results = []

    if os.path.exists(cppcheck_result_file):
        with open(cppcheck_result_file, "r") as f:
            try:
                # read the result XML file
                root = ET.XML(f.read())
                # obtain the version of cppcheck

                # iterate all the error reports
                for error in root.findall("errors/error"):
                    bug_type = error.get("id")
                    if bug_type in CPPCHECK_CHECK_LIST:
                        bug_locs = error.findall("location")
                        bug_msg = error.get("msg")
                        bug_loc = int(bug_locs[0].get("line")) if len(
                            bug_locs) > 0 else -1
                        bug_file = bug_locs[0].get("file") if len(
                            bug_locs) > 0 else ""

                        cppcheck_results.append({"tool": "Cppcheck", "bug_type": bug_type, "bug_file": bug_file,
                                                 "bug_func": "-", "bug_loc": bug_loc, "bug_msg": bug_msg})
            except xml.etree.ElementTree.ParseError as err:
                logging.warning(err)

    return cppcheck_results


def collect_infer_results(app, output_folder):
    infer_result_file = os.path.join(output_folder, f"infer-{app}.json")
    infer_results = []

    if os.path.exists(infer_result_file):
        with open(infer_result_file, "r") as f:
            try:
                report = json.load(f)

                # find bugs
                if len(report) >= 0:
                    for bug in report:
                        bug_type = bug["bug_type"]
                        if bug_type in INFER_CHECK_LIST:
                            bug_file = bug["file"]
                            bug_msg = bug["qualifier"]
                            bug_func = bug["procedure"]
                            bug_loc = bug["line"]
                            infer_results.append({"tool": "Infer", "bug_type": bug_type, "bug_file": bug_file,
                                                  "bug_func": bug_func, "bug_loc": bug_loc, "bug_msg": bug_msg})
            except json.JSONDecodeError as err:
                logging.warning(err)

    return infer_results


def collect_csa_results(app, output_folder):
    csa_result_files = glob(os.path.join(output_folder, f"csa-{app}/*/*plist"))
    csa_results = []

    if len(csa_result_files) > 0:
        for report in csa_result_files:
            try:
                with open(report, "r") as f:
                    # obtain the json data from the plist file
                    report_json = Plist(f.read()).getjson()
                    # no issue is reported, skip
                    if len(report_json["diagnostics"]) == 0:
                        continue

                    bug_file = report_json["files"][0]
                    for bug in report_json["diagnostics"]:
                        # obtain the bug type and the name of function
                        bug_type = bug["check_name"]
                        if bug_type in CSA_CHECK_LIST:
                            bug_func = bug["issue_context"]
                            bug_msg = bug["description"]
                            bug_loc = int(bug["location"]["line"])
                            csa_results.append({"tool": "CSA", "bug_type": bug_type, "bug_file": bug_file,
                                                        "bug_func": bug_func, "bug_loc": bug_loc, "bug_msg": bug_msg})
            except json.JSONDecodeError as err:
                logging.warning(err)

    return csa_results


def collect_results(app, output_folder):
    cppcheck_res = collect_cppcheck_results(app, output_folder)
    infer_res = collect_infer_results(app, output_folder)
    csa_res = collect_csa_results(app, output_folder)

    return cppcheck_res, infer_res, csa_res


def collect_common_reports_of(res1, res2, check_func=False):
    common_reports = {}

    for res1_item in res1:
        for res2_item in res2:
            r1_loc = res1_item["bug_loc"]
            r2_loc = res2_item["bug_loc"]
            if r1_loc == r2_loc:
                r1_file = os.path.basename(res1_item["bug_file"])
                r2_file = os.path.basename(res2_item["bug_file"])
                if r1_file == r2_file:
                    if check_func and "bug_func" in res1_item and "bug_func" in res2_item:
                        r1_func = res1_item["bug_func"]
                        r2_func = res2_item["bug_func"]
                        if r1_func == r2_func:
                            common_reports[f"{r1_file}#{r1_loc}"] = [res1_item, res2_item]
                    else:
                        common_reports[f"{r1_file}#{r1_loc}"] = [res1_item, res2_item]

    return common_reports


def reform(record):
    return {
        f"{os.path.basename(record['bug_file'])}#{record['bug_loc']}": record
    }


def merge_of(res1, res2):
    merge_res = {}

    res1_len, res2_len = len(res1), len(res2)

    if res1_len == 0 and res2_len == 0:
        return {}
    elif res1_len != 0 and res2_len != 0:
        for key in res1:
            if key in res2:
                merge_res[key] = list(
                    filter(lambda x: x not in res2[key], res1[key])) + res2[key]
            else:
                merge_res[key] = res1[key]
        for key in res2:
            if key not in res1:
                merge_res[key] = res2[key]
    else:
        return res1 if res1_len != 0 else res2

    return merge_res


def collect_typed_reports(tool_results, by_type=True):
    pass


def collect_typed_reports_dict(app, cppcheck_res, infer_res, csa_res):
    collected_results = {"Cppcheck": {}, "Infer": {}, "CSA": {}, "All": {}}
    summarized_results = {"BOF": {}, "DBZ": {}, "ML": {}, "UVA": {}, "NPD": {}, "UB": {}}

    key_list = CPPCHECK_TYPED_CHECK_DICT.keys()
    for key in key_list:
        collected_results["Cppcheck"][key] = list(filter(lambda x: x["bug_type"] in CPPCHECK_TYPED_CHECK_DICT[key], cppcheck_res))
        summarized_results[key]["Cppcheck"] = len(collected_results["Cppcheck"][key])

        collected_results["Infer"][key] = list(filter(lambda x: x["bug_type"] in INFER_TYPED_CHECK_DICT[key], infer_res))
        summarized_results[key]["Infer"] = len(collected_results["Infer"][key])

        collected_results["CSA"][key] = list(filter(lambda x: x["bug_type"] in CSA_TYPED_CHECK_DICT[key], csa_res))
        summarized_results[key]["CSA"] = len(collected_results["CSA"][key])

        collected_results["All"][key] = collected_results["Cppcheck"][key] + \
                                        collected_results["Infer"][key] + \
                                        collected_results["CSA"][key]
        summarized_results[key]["All"] = len(collected_results["All"][key])

    # print(f"========== {app} ===========")
    # df = pd.DataFrame(summarized_results)
    # print(df.to_string())
    # print("===============================")

    return collected_results, summarized_results


def collect_common_reports(cppcheck_res, infer_res, csa_res):
    cpp_infer_common = collect_common_reports_of(cppcheck_res, infer_res,
                                                 False)
    cpp_csa_common = collect_common_reports_of(cppcheck_res, csa_res, False)
    infer_csa_common = collect_common_reports_of(infer_res, csa_res, True)
    merge_res = merge_of(cpp_infer_common, merge_of(cpp_csa_common, infer_csa_common))

    return merge_res


def run_one(app, app_file, root_folder, output_folder):
    # obtain the source code folder of this application
    app_pkg = os.path.basename(app_file)
    app_src_folder = os.path.join(root_folder, app)

    #
    run_status = {
        f"{app}": {"files": 0, "loc": 0, "run_time": [], "run_failed": []}
    }
    if os.path.exists(app_file):
        try:
            print("Processing %s ..." % app_pkg)

            if os.path.exists(app_src_folder):
                shutil.rmtree(app_src_folder)
            # extract this package
            sp.run(f"tar -xf {app_pkg}",
                   shell=True,
                   check=True,
                   cwd=root_folder)

            # configure this package
            ret = sp.run(f"./configure > /dev/null 2>&1",
                         shell=True, check=True, cwd=app_src_folder)

            # make statistic
            app_src_files_number, app_code_line_number = make_line_number_statistic(
                app_src_folder)
            print("[%s]: #Files: %d, #LOC: %d" %
                  (app, app_src_files_number, app_code_line_number))
            run_status[f"{app}"]["files"] = app_src_files_number
            run_status[f"{app}"]["loc"] = app_code_line_number

            # run cppcheck tool
            print("Run Cppcheck ...")
            try:
                timer_start = time.process_time()
                run_cppcheck(app, app_src_folder, output_folder, timeout=40 * 60)
                timer_stop = time.process_time()
                run_status[f"{app}"]["run_time"].append(
                    {"Cppcheck": (timer_stop - timer_start) * 1000})
            except sp.CalledProcessError as err:
                logging.warning(f"{err}: {err.stderr}")
                run_status[f"{app}"]["run_failed"].append(
                    {"Cppcheck": f"{err}: {err.stderr}"})
            except sp.TimeoutExpired as err:
                run_status[f"{app}"]["run_failed"].append(
                    {"Cppcheck": f"{err}: {err.stderr}"})

            # run infer tool
            print("Run Infer ...")
            try:
                timer_start = time.process_time()
                run_infer(app, app_src_folder, output_folder, timeout=60 * 60)
                timer_stop = time.process_time()
                run_status[f"{app}"]["run_time"].append(
                    {"Infer": (timer_stop - timer_start) * 1000})
            except sp.CalledProcessError as err:
                logging.warning(f"{err}: {err.stderr}")
                run_status[f"{app}"]["run_failed"].append(
                    {"Infer": f"{err}: {err.stderr}"})
            except sp.TimeoutExpired as err:
                run_status[f"{app}"]["run_failed"].append(
                    {"Infer": f"{err}: {err.stderr}"})

            # run CSA tool
            print("Run CSA ...")
            try:
                timer_start = time.process_time()
                run_csa(app, app_src_folder, output_folder, timeout=40 * 60)
                timer_stop = time.process_time()
                run_status[f"{app}"]["run_time"].append(
                    {"CSA": (timer_stop - timer_start) * 1000})
            except sp.CalledProcessError as err:
                logging.warning(f"{err}: {err.stderr}")
                run_status[f"{app}"]["run_failed"].append(
                    {"CSA": f"{err}: {err.stderr}"})
            except sp.TimeoutExpired as err:
                run_status[f"{app}"]["run_failed"].append(
                    {"Infer": f"{err}: {err.stderr}"})

        except sp.CalledProcessError as err:
            logging.warning(f"{err}: {err.stderr}")
        finally:
            # clean source folder
            if os.path.exists(app_src_folder):
                shutil.rmtree(app_src_folder)

    return run_status


def write_results(workbook, common_report_style, app, cppcheck_res, infer_res, csa_res, common_reports_list,
                  app_typed_summarized_res):
    worksheet = workbook.add_worksheet(app)
    headers = {
        "tool": "Tool",
        "bug_type": "Bug Type",
        "bug_file": "Bug File",
        "bug_func": "Function",
        "bug_loc": "Location",
        "bug_msg": "Message"
    }

    worksheet.write_row(row=0, col=0, data=headers.values())
    offset = write_tool_results(worksheet, common_report_style, cppcheck_res, headers, 1, common_reports_list)
    offset = write_tool_results(worksheet, common_report_style, infer_res, headers, offset, common_reports_list)
    offset = write_tool_results(worksheet, common_report_style, csa_res, headers.keys(), offset, common_reports_list)

    write_summarized_reports(app_typed_summarized_res, worksheet, offset+2)

def write_tool_results(worksheet, common_report_style, tool_res, header_keys, offset, common_reports_list):
    index = 0
    if len(tool_res) > 0:
        for index, item in enumerate(tool_res):
            row = map(lambda field_id: item.get(field_id, ""), header_keys)
            item_key = f"{os.path.basename(item['bug_file'])}#{item['bug_loc']}"
            if item_key in common_reports_list:
                worksheet.write_row(row=offset + index, col=0, data=row, cell_format=common_report_style)
            else:
                worksheet.write_row(row=offset + index, col=0, data=row)
    return offset + index + 1 if len(tool_res) > 0 else offset + index


def write_summarized_reports(app_typed_summarized_res, worksheet, offset):
    # write header (bug class)
    bug_class = list(app_typed_summarized_res.keys())
    worksheet.write_row(row=offset, col=0, data=["Tool"] + bug_class)

    # write data for each tool
    tool_list = app_typed_summarized_res["BOF"].keys()
    for index, tool in enumerate(tool_list):
        row = [tool] + list(map(lambda bug: app_typed_summarized_res[bug][tool], bug_class))
        worksheet.write_row(row=offset + index + 1, col=0, data=row)


def main(argv: List[str], start_time) -> None:
    # set logging.INFO rather than logging.DEBUG.
    logging.basicConfig(level=logging.INFO)

    # parse the command line arguments
    app_folder, output_folder, excel_file, collect_data_only = parse_args(argv)

    #
    if os.path.exists(app_folder):
        # create output folder
        os.makedirs(output_folder, exist_ok=True)

        with xlsxwriter.Workbook(excel_file) as workbook:
            common_report_style = workbook.add_format({"bold": True, "font_color": 'red'})
            all_app_files = glob(os.path.join(app_folder, "*tar*"))
            all_run_status = []
            all_typed_reports_dict = {}
            all_typed_summarized_dict = {}
            all_common_reports = []
            for app_file in all_app_files:
                root_folder = os.path.dirname(app_file)
                app = re.findall(r'([\w|_|\-|\.]+)\.tar.*',
                                 os.path.basename(app_file))[0]

                if not collect_data_only:
                    all_run_status.append(run_one(app, app_file, root_folder, output_folder))
                cppcheck_res, infer_res, csa_res = collect_results(app, output_folder)
                all_typed_reports_dict[app], all_typed_summarized_dict[app] = collect_typed_reports_dict(app, cppcheck_res, infer_res, csa_res)
                common_reports_list = collect_common_reports(cppcheck_res, infer_res, csa_res)
                all_common_reports.append({app: common_reports_list})
                write_results(workbook, common_report_style, app,
                              cppcheck_res, infer_res, csa_res, common_reports_list, all_typed_summarized_dict[app])

        log_file = os.path.join(output_folder, "run_status-log.json")
        with open(log_file, "w") as f:
            json.dump(all_run_status, f, indent=3)
        typed_report_dict_log_file = os.path.join(output_folder, "typed_reports-log.json")
        with open(typed_report_dict_log_file, "w") as f:
            json.dump(all_typed_reports_dict, f, indent=3)
        typed_report_summarized_file = os.path.join(output_folder, "typed_reports_summarized-log.json")
        with open(typed_report_summarized_file, "w") as f:
            json.dump(all_typed_summarized_dict, f, indent=3)
        common_reports_log_file = os.path.join(output_folder, "common-reports.json")
        with open(common_reports_log_file, "w") as f:
            json.dump(all_common_reports, f, indent=3)


if __name__ == "__main__":
    start_time = datetime.now()
    main(sys.argv, start_time)
    end_time = datetime.now()

    print("\nstart time: ", start_time)
    print("end time: ", end_time)
    print("@@@ Finished @@@")
