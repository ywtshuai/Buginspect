#!/usr/bin/env python3
# -*- coding: UTF-8 -*-
import getopt
import json
import logging
import os
import re
import shutil
import subprocess as sp
import sys
from concurrent.futures import ThreadPoolExecutor
from datetime import datetime
from glob import glob
from multiprocessing import cpu_count, Pool
from typing import List
import xml.etree.ElementTree as ET
import pandas as pd
import xlsxwriter

from plist.plist import Plist


def print_results(results_dict, tool_name):
    print(f"========== {tool_name} ===========")
    pd.set_option('display.float_format', '{:.2f}%'.format)
    df = pd.DataFrame(results_dict)
    print(df.to_string(index=False))
    print("===============================")


def store_result_data(res_dict, cwe_id, tp, fp, tn, fn, bugs, files):
    fp_rate = 100*fp / (fp + tn) if (fp + tn) != 0 else 0
    tp_rate = 100*tp / (tp + fn) if (tp + fn) != 0 else 0
    res_dict["CWE-ID"].append(cwe_id)
    res_dict["TP"].append(tp)
    res_dict["FP"].append(fp)
    res_dict["TN"].append(tn)
    res_dict["FN"].append(fn)
    res_dict["FPR"].append(fp_rate)
    res_dict["TPR"].append(tp_rate)
    res_dict["Bugs"].append(bugs)
    res_dict["Files"].append(files)


def export_tool_fp_results(workbook, data_list, sheet_name=None):
    worksheet = workbook.add_worksheet(sheet_name)
    worksheet.write_row(row=0, col=0, data=["CWE-Id", "Bug Type", "Bug File", "Function", "Location"])
    header_keys = ["cwe_id", "bug_type", "bug_file", "bug_func", "bug_loc"]
    for index, item in enumerate(data_list):
        row = map(lambda field_id: item.get(field_id, ""), header_keys)
        worksheet.write_row(row=index + 1, col=0, data=row)


class JulietExecutor(object):

    def __init__(self, argv):

        # set up the options of analysis tools
        self.CPPCHECK = "cppcheck"
        self.INFER = "infer"
        self.CSA = "scan-build"
        self.CPPCHECK_OPTS = "-DAF_INET=1 -DINADDR_ANY=1 --library=posix --platform=unix64 --enable=warning " \
                             "--xml -j {}".format(cpu_count())
        self.INFER_OPTS = "--keep-going --biabduction --bufferoverrun --liveness --quandary --siof --uninit"
        self.CSA_OPTS = "-plist"

        # used to store false positive results
        self.cppcheck_fp_report_list = []
        self.infer_fp_report_list = []
        self.csa_fp_report_list = []

        # initialize the juliet root folder and the output folder
        self.juliet_folder = ""
        self.parse_args(argv)
        # parse the input arguments
        self.JULIET_HEADER = os.path.join(self.juliet_folder, 'testcasesupport')
        self.JULIET_TESTCASES_ROOT = os.path.join(self.juliet_folder, 'testcases')
        self.output_folder = os.path.join(os.path.dirname(__file__), str(datetime.now().strftime('%Y%m%d-%H%M%S')))
        # analysis results
        self.cppcheck_results_dict = {"CWE-ID": [], "FP": [], "TP": [], "FN": [], "TN": [],
                                      "FPR": [], "TPR": [], "Bugs": [], "Files": []}
        self.infer_results_dict = {"CWE-ID": [], "FP": [], "TP": [], "FN": [], "TN": [],
                                   "FPR": [], "TPR": [], "Bugs": [], "Files": []}
        self.csa_results_dict = {"CWE-ID": [], "FP": [], "TP": [], "FN": [], "TN": [],
                                 "FPR": [], "TPR": [], "Bugs": [], "Files": []}

        # only analysis the following CWE packages
        self.cwe_list = {
            # each CWE list contains the bug types which can be reported by the analysis tools
            # these types can be found by: 1) Cppcheck: run command `cppcheck --errorlist`
            #                              2) Infer: https://fbinfer.com/docs/all-issue-types/
            #                              3) CSA: run command `scan-build --help`, and search in `AVAILABLE CHECKERS`
            "CWE121_Stack_Based_Buffer_Overflow": ['arrayIndexOutOfBounds', 'bufferAccessOutOfBounds', 'arrayIndexOutOfBoundsCond',
                                                   'BUFFER_OVERRUN_L1', 'BUFFER_OVERRUN_L2', 'BUFFER_OVERRUN_L3',
                                                   'BUFFER_OVERRUN_L4', 'BUFFER_OVERRUN_L5', 'BUFFER_OVERRUN_S2',
                                                   'BUFFER_OVERRUN_U5'],
            "CWE122_Heap_Based_Buffer_Overflow": ['arrayIndexOutOfBounds', 'bufferAccessOutOfBounds', 'arrayIndexOutOfBoundsCond',
                                                  'BUFFER_OVERRUN_L1', 'BUFFER_OVERRUN_L2', 'BUFFER_OVERRUN_L3',
                                                  'BUFFER_OVERRUN_L4', 'BUFFER_OVERRUN_L5', 'BUFFER_OVERRUN_S2',
                                                  'BUFFER_OVERRUN_U5'],
            "CWE369_Divide_by_Zero": ['zerodiv',
                                      'DIVIDE_BY_ZERO',
                                      'core.DivideZero'],
            "CWE401_Memory_Leak": ['memleak',
                                   'MEMORY_LEAK_C', 'MEMORY_LEAK_CPP',
                                   'cplusplus.NewDeleteLeaks', 'unix.Malloc'],
            "CWE416_Use_After_Free": ['deallocuse',
                                      'USE_AFTER_FREE', 'USE_AFTER_FREE_LATENT',
                                      'cplusplus.NewDelete', 'unix.Malloc'],
            "CWE457_Use_of_Uninitialized_Variable": ['uninitvar', 'uninitdata', 'uninitStructMember',
                                                     'UNINITIALIZED_VALUE', 'PULSE_UNINITIALIZED_VALUE',
                                                     'core.uninitialized.ArraySubscript', 'core.uninitialized.Assign',
                                                     'core.uninitialized.Branch', 'core.uninitialized.UndefReturn',
                                                     'core.uninitialized.CapturedBlockVariable', 'core.CallAndMessage'],
            "CWE476_NULL_Pointer_Dereference": ['nullPointer',
                                                'NULLPTR_DEREFERENCE', 'NULL_DEREFERENCE',
                                                'core.NullDereference'],
            "CWE758_Undefined_Behavior": ['uninitvar', 'negativeArraySize',
                                          'EMPTY_VECTOR_ACCESS', 'UNINITIALIZED_VALUE',
                                          'core.UndefinedBinaryOperatorResult']
        }

    def parse_args(self, argv: List[str]):
        # parse the command-line arguments using the 'getopt' module
        try:
            opts, args = getopt.getopt(argv[1:], "hf:o:",
                                       ["help", "project=", "output"])
        except getopt.GetoptError as err:
            logging.error("%s" % err)
            sys.exit(1)

        # process the options list into elements of a list
        # parse command line arguments
        for opt, arg in opts:
            if opt in ("-f", "--juliet-folder"):
                self.juliet_folder = arg if os.path.isabs(arg) else \
                    os.path.join(os.path.dirname(__file__), os.path.realpath(arg))
            if opt in ("-o", "--output-folder"):
                self.output_folder = arg if os.path.isabs(arg) else \
                    os.path.join(os.path.dirname(__file__), os.path.realpath(arg))

        # check if the source code folder of juliet test suite is specified
        if self.juliet_folder == "":
            logging.error("-f is not specified, or the string not specified")
            sys.exit(2)

    def run_cppcheck(self):
        # make directory to save intermediate results
        cppcheck_out_folder = os.path.join(self.output_folder, self.CPPCHECK)
        if not os.path.exists(cppcheck_out_folder):
            os.mkdir(cppcheck_out_folder)

        # iterate all the CWE packages
        for cwe in self.cwe_list.keys():
            print(f"Checking {cwe} ...")

            cwe_path = os.path.join(self.JULIET_TESTCASES_ROOT, cwe)
            if not os.path.exists(cwe_path):
                continue

            for juliet_opt in ["-DOMITGOOD", "-DOMITBAD"]:
                cppcheck_cmd = f"{self.CPPCHECK} -I{self.JULIET_HEADER} {self.CPPCHECK_OPTS} {juliet_opt} {cwe_path}"
                # run this analysis command
                process = sp.run(cppcheck_cmd.split(' '), capture_output=True)
                with open(f"{cppcheck_out_folder}/{cwe}{juliet_opt}-stdout.txt", "w") as f:
                    f.write(process.stdout.decode("utf-8"))
                with open(f"{cppcheck_out_folder}/{cwe}{juliet_opt}-stderr.xml", "w") as f:
                    f.write(process.stderr.decode("utf-8"))

    def collect_cppcheck_results_by_opt(self, cwe_res_xml_file, cwe, cwe_id, opt):
        tp, fp, tn, fn, bugs, files = 0, 0, 0, 0, 0, 0
        bug_detected_dict = {}
        with open(cwe_res_xml_file, "r") as f:
            # read the result XML file
            root = ET.XML(f.read())

            # iterate all the error reports
            for error in root.findall("errors/error"):
                # obtain the bug type
                bug_type = error.get("id")
                bug_file = error.get("file0")
                if bug_file not in bug_detected_dict:
                    bug_detected_dict[bug_file] = []

                if bug_type in self.cwe_list[cwe]:
                    if opt == "-DOMITBAD":
                        fp += 1
                    elif opt == "-DOMITGOOD":
                        tp += 1
                        bug_locs = error.findall("location")
                        if len(bug_locs) != 0:
                            self.cppcheck_fp_report_list.append({"cwe_id": cwe_id, "bug_type": bug_type,
                                                                 "bug_file": bug_file,
                                                                 "bug_func": "-",
                                                                 "bug_loc": bug_locs[0].get("line")})
                    bug_detected_dict[bug_file].append(bug_type)
                bugs += 1
            if opt == "-DOMITGOOD":
                # find all the files with no relevant bug is reported (have bug, no report)
                fn = len([file for file, detected_list in bug_detected_dict.items() if len(detected_list) == 0])
            elif opt == "-DOMITBAD":
                # find all the files with no relevant bug is reported (no bug, no report)
                tn = len([file for file, detected_list in bug_detected_dict.items() if len(detected_list) == 0])
            files = len(bug_detected_dict)
        return tp, fp, tn, fn, bugs, files

    def collect_cppcheck_results(self):
        # obtain the result folder.
        cppcheck_res_folder = os.path.join(self.output_folder, self.CPPCHECK)

        t_tp, t_fp, t_tn, t_fn, t_bugs, t_files = 0, 0, 0, 0, 0, 0
        # iterate all the CWE packages
        for cwe in self.cwe_list.keys():
            # obtain the CWE id
            cwe_id = re.findall(r"CWE(\d+)_.*", cwe)[0]

            # construct the path of result xml file
            opt_tp, opt_fp, opt_tn, opt_fn, opt_bugs, opt_files = 0, 0, 0, 0, 0, 0
            for juliet_opt in ["-DOMITGOOD", "-DOMITBAD"]:
                cwe_res_xml_file = f"{cppcheck_res_folder}/{cwe}{juliet_opt}-stderr.xml"
                if not os.path.exists(cwe_res_xml_file):
                    continue

                tp, fp, tn, fn, bugs, files = self.collect_cppcheck_results_by_opt(cwe_res_xml_file, cwe, cwe_id, juliet_opt)
                opt_tp += tp
                opt_fp += fp
                opt_tn += tn
                opt_fn += fn
                opt_bugs += bugs
                opt_files += files
            store_result_data(self.cppcheck_results_dict, cwe_id, opt_tp, opt_fp, opt_tn, opt_fn, opt_bugs, opt_files)
            # store all
            t_fp += opt_fp
            t_tp += opt_tp
            t_fn += opt_fn
            t_tn += opt_tn
            t_bugs += opt_bugs
            t_files += opt_files
        store_result_data(self.cppcheck_results_dict, "All", t_tp, t_fp, t_tn, t_fn, t_bugs, t_files)

    def run_infer(self):
        # iterate all the CWE packages
        for cwe in self.cwe_list.keys():
            print(f"Checking {cwe} ...")
            # obtain the output folder of this CWE
            cwe_path = os.path.join(self.JULIET_TESTCASES_ROOT, cwe)
            cwe_output_folder = os.path.join(self.output_folder, self.INFER, cwe)

            # obtain all the Makefiles
            all_mk_files = glob(os.path.join(cwe_path, 'Makefile'))
            all_mk_files.extend(glob(os.path.join(cwe_path, "s*/Makefile")))

            # iterate all the Makefile
            for sub_mk_file in all_mk_files:
                sub_mk_path = os.path.dirname(sub_mk_file)
                sub_dir_name = sub_mk_path.split("/")[-1]
                sub_dir_name = "" if sub_dir_name.startswith("CWE") else sub_dir_name

                # obtain the analysis command
                cwe_sub_output_folder = os.path.join(cwe_output_folder, "tmp")
                infer_command = f"{self.INFER} {self.INFER_OPTS} -o {cwe_sub_output_folder} run -- " \
                                f"make individuals -j {cpu_count()}"
                # execute the command
                try:
                    process = sp.run(infer_command, capture_output=True, cwd=sub_mk_path, shell=True)

                    # save the report.json file
                    infer_report_file = os.path.join(cwe_sub_output_folder, "report.json")
                    if os.path.exists(infer_report_file):
                        spliter = "" if sub_dir_name == "" else "-"
                        shutil.copy(infer_report_file, os.path.join(cwe_output_folder,
                                                                    f"{cwe}{spliter}{sub_dir_name}.json"))
                except sp.CalledProcessError as err:
                    logging.warning(f"Error when executing `{infer_command}`: {err}")
                finally:
                    # delete the temporary output folder
                    if os.path.exists(cwe_sub_output_folder):
                        shutil.rmtree(cwe_sub_output_folder)

    def collect_infer_results(self):
        # obtain the result folder.
        infer_res_folder = os.path.join(self.output_folder, self.INFER)

        t_tp, t_fp, t_tn, t_fn, t_bugs, t_files = 0, 0, 0, 0, 0, 0
        # iterate all the result folders
        for cwe in self.cwe_list.keys():
            tp, fp, tn, fn, bugs, files = 0, 0, 0, 0, 0, 0
            # check if the result folder of CWE exists
            infer_cwe_res_folder = os.path.join(infer_res_folder, cwe)
            if not os.path.exists(infer_cwe_res_folder):
                continue

            # obtain the CWE id
            cwe_id = re.findall(r"CWE(\d+)_.*", cwe)[0]

            # this dict variable is used to check whether a bug is correctly 'reported'
            # if its 'good' list have no item (i.e. the file have no bug, and no bug is reported) -> true negative;
            # if its 'bad' list have no item (i.e., the file have bug, but no related bug is reported) -> false negative
            bug_detected_dict = {}
            # iterate all the reported bugs for this CWE
            for report_json in glob(f"{infer_cwe_res_folder}/*.json"):
                # open the json file corresponding to the test file
                with open(report_json, "r") as f:
                    report = json.load(f)

                # no issue is found
                if len(report) == 0:
                    continue
                for bug in report:
                    bug_type = bug["bug_type"]
                    bug_file = bug["file"]
                    bug_procedure = bug["procedure"]
                    if bug_file not in bug_detected_dict:
                        bug_detected_dict[bug_file] = {"bad": [], "good": []}

                    if bug_type in self.cwe_list[cwe]:
                        if "bad" in bug["procedure"]:
                            tp += 1
                            bug_detected_dict[bug_file]["bad"].append(bug_procedure)
                        elif "good" in bug["procedure"]:
                            fp += 1
                            bug_detected_dict[bug_file]["good"].append(bug_procedure)
                            self.infer_fp_report_list.append({"cwe_id": cwe_id, "bug_type": bug_type,
                                                              "bug_file": bug_file, "bug_func": bug_procedure,
                                                              "bug_loc": bug["line"]})
                    bugs += 1
            # find all the files with no relevant bug is reported (have bug, no report)
            fn = len([file for file, detected_list in bug_detected_dict.items() if len(detected_list["bad"]) == 0])
            # find all the files with no relevant bug is reported (no bug, no report)
            tn = len([file for file, detected_list in bug_detected_dict.items() if len(detected_list["good"]) == 0])
            files = len(bug_detected_dict)
            store_result_data(self.infer_results_dict, cwe_id, tp, fp, tn, fn, bugs, files)
            # store all
            t_tp += tp
            t_fp += fp
            t_tn += tn
            t_fn += fn
            t_bugs += bugs
            t_files += files
        store_result_data(self.infer_results_dict, "All", t_tp, t_fp, t_tn, t_fn, t_bugs, t_files)

    def run_csa(self):
        # iterate all the CWE packages
        for cwe in self.cwe_list.keys():
            print(f"Checking {cwe} ...")

            cwe_path = os.path.join(self.JULIET_TESTCASES_ROOT, cwe)
            if not os.path.exists(cwe_path):
                continue

            # obtain all the sub-path of Makefile
            all_mk_files = glob(os.path.join(cwe_path, "Makefile"))
            all_mk_files.extend(glob(os.path.join(cwe_path, "s*/Makefile")))
            # obtain the output folder
            cwe_output_folder = os.path.join(self.output_folder, self.CSA, cwe)

            # iterate all the Makefiles
            for mk_file in all_mk_files:
                # obtain the path of Makefile and the id of subdirectory
                mk_file_path = os.path.dirname(mk_file)
                sub_dir_name = mk_file_path.split("/")[-1]
                sub_dir_name = "" if sub_dir_name.startswith("CWE") else sub_dir_name

                # obtain the analysis command
                cwe_sub_output_folder = os.path.join(cwe_output_folder, sub_dir_name)
                csa_command = f"{self.CSA} {self.CSA_OPTS} -o {cwe_sub_output_folder} " \
                              f"make individuals -j {cpu_count()}"
                # execute the command
                try:
                    process = sp.run(csa_command, capture_output=True, cwd=mk_file_path, shell=True)
                except sp.CalledProcessError as err:
                    logging.warning(f"Error when executing `{csa_command}`: {err}")

    def collect_csa_results(self):
        # obtain the result folder.
        csa_res_folder = os.path.join(self.output_folder, self.CSA)

        # result dict
        t_tp, t_fp, t_tn, t_fn, t_bugs, t_files = 0, 0, 0, 0, 0, 0

        # iterate all the CWE packages
        for cwe in self.cwe_list.keys():
            tp, fp, tn, fn, bugs, files = 0, 0, 0, 0, 0, 0
            # obtain the CWE result folder and bug report files
            cwe_res_folder = os.path.join(csa_res_folder, cwe)
            if not os.path.exists(cwe_res_folder):
                continue

            # obtain the CWE id
            cwe_id = re.findall(r"CWE(\d+)_.*", cwe)[0]

            # obtain the path of all plist files
            cwe_report_file_list = glob(os.path.join(cwe_res_folder, "*/*.plist"))
            cwe_report_file_list.extend(glob(os.path.join(cwe_res_folder, "s*/*/*.plist")))

            if len(cwe_report_file_list) == 0:
                store_result_data(self.csa_results_dict, cwe_id, 0, 0, 0, 0, 0, 0)
                continue
            else:
                bug_detected_dict = {}
                for single_report in cwe_report_file_list:
                    with open(single_report, "r") as f:
                        # obtain the json data from the plist file
                        report_json = Plist(f.read()).getjson()
                        # no issue is reported, skip
                        if len(report_json["diagnostics"]) == 0:
                            continue

                        bug_file = report_json["files"][0]
                        if bug_file not in bug_detected_dict:
                            bug_detected_dict[bug_file] = {"bad": [], "good": []}
                        for bug in report_json["diagnostics"]:
                            # obtain the bug type and the name of function
                            bug_type = bug['check_name']
                            if bug_type in self.cwe_list[cwe]:
                                bug_func = bug['issue_context']
                                if "bad" in bug_func:
                                    tp += 1
                                    bug_detected_dict[bug_file]["bad"].append(bug_func)
                                elif "good" in bug_func:
                                    fp += 1
                                    bug_detected_dict[bug_file]["good"].append(bug_func)
                                    self.csa_fp_report_list.append({"cwe_id": cwe_id, "bug_type": bug_type,
                                                                    "bug_file": bug_file, "bug_func": bug_func,
                                                                    "bug_loc": bug["location"]["line"]})
                            bugs += 1
                # find all the files with no relevant bug is reported (have bug, no report)
                fn = len([file for file, detected_list in bug_detected_dict.items() if len(detected_list["bad"]) == 0])
                # find all the files with no relevant bug is reported (no bug, no report)
                tn = len([file for file, detected_list in bug_detected_dict.items() if len(detected_list["good"]) == 0])
                files = len(bug_detected_dict)
                store_result_data(self.csa_results_dict, cwe_id, tp, fp, tn, fn, bugs, files)
                # store all
                t_tp += tp
                t_fp += fp
                t_tn += tn
                t_fn += fn
                t_bugs += bugs
                t_files += files
        store_result_data(self.csa_results_dict, "All", t_tp, t_fp, t_tn, t_fn, t_bugs, t_files)

    def exec(self):
        # create output folder to store intermediate files
        if not os.path.exists(self.output_folder):
            os.mkdir(self.output_folder)

        # run cppcheck
        print(f"Run {self.CPPCHECK} ...")
        self.clean_juliet_source_dir()
        self.run_cppcheck()

        # run csa
        print(f"Run {self.CSA} ...")
        self.clean_juliet_source_dir()
        self.run_csa()

        # run infer
        print(f"Run {self.INFER} ...")
        self.clean_juliet_source_dir()
        self.run_infer()

    def clean_juliet_source_dir(self):
        all_mk_files_path = glob(os.path.join(self.JULIET_TESTCASES_ROOT, "*/Makefile"))
        all_mk_files_path.extend(glob(os.path.join(self.JULIET_TESTCASES_ROOT, "*/s*/Makefile")))

        for mk_file in all_mk_files_path:
            mk_file_dir = os.path.dirname(mk_file)
            try:
                sp.run(f"make clean", cwd=mk_file_dir, shell=True, capture_output=True)
            except sp.CalledProcessError as err:
                logging.warning(f"Clean the folder '{mk_file_dir}' failed: {err}")

    def collect_results(self):
        # collect Cppcheck results
        self.collect_cppcheck_results()
        # collect Infer results
        self.collect_infer_results()
        # collect CSA results
        self.collect_csa_results()

    def print_tool_results(self):
        print_results(self.cppcheck_results_dict, "Cppcheck")
        print_results(self.csa_results_dict, "CSA")
        print_results(self.infer_results_dict, "Infer")

    def export_fp_results(self, excel_file_path):
        if os.path.exists(excel_file_path):
            shutil.rmtree(excel_file_path)
        with xlsxwriter.Workbook(excel_file_path) as workbook:
            export_tool_fp_results(workbook, self.cppcheck_fp_report_list, f"{self.CPPCHECK.upper()} bug reports")
            export_tool_fp_results(workbook, self.infer_fp_report_list, f"{self.INFER.upper()} bug reports")
            export_tool_fp_results(workbook, self.csa_fp_report_list, f"CSA bug reports")


def main(argv: List[str]) -> None:
    # set logging.INFO rather than logging.DEBUG.
    logging.basicConfig(level=logging.INFO)

    je = JulietExecutor(argv)
    je.exec()
    je.collect_results()
    je.print_tool_results()
    # je.export_fp_results("false_positive_reports.xlsx")


if __name__ == "__main__":
    start_time = datetime.now()
    main(sys.argv)
    end_time = datetime.now()

    print("\nstart time: ", start_time)
    print("end time: ", end_time)
    print("@@@ Finished @@@")
