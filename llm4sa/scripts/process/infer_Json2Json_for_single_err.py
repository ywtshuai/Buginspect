#!/usr/bin/env python3
# -*- coding: UTF-8 -*-

import os, sys
import re
import argparse
import getopt
import datetime
import logging
import json
from typing import List
from _ctypes import PyObj_FromPtr

infer_output = "infer_output/"

Bug_Type = [
    "NULL_DEREFERENCE",
    "RESOURCE_LEAK"
    ]
class NoIndent(object):
    """ Value wrapper. """
    def __init__(self, value):
        self.value = value


class MyEncoder(json.JSONEncoder):
    FORMAT_SPEC = '@@{}@@'
    regex = re.compile(FORMAT_SPEC.format(r'(\d+)'))

    def __init__(self, **kwargs):
        # Save copy of any keyword argument values needed for use here.
        self.__sort_keys = kwargs.get('sort_keys', None)
        super(MyEncoder, self).__init__(**kwargs)

    def default(self, obj):
        return (self.FORMAT_SPEC.format(id(obj)) if isinstance(obj, NoIndent)
                else super(MyEncoder, self).default(obj))

    def encode(self, obj):
        format_spec = self.FORMAT_SPEC  # Local var to expedite access.
        json_repr = super(MyEncoder, self).encode(obj)  # Default JSON.

        # Replace any marked-up object ids in the JSON repr with the
        # value returned from the json.dumps() of the corresponding
        # wrapped Python object.
        for match in self.regex.finditer(json_repr):
            # see https://stackoverflow.com/a/15012814/355230
            id = int(match.group(1))
            no_indent = PyObj_FromPtr(id)
            json_obj_repr = json.dumps(no_indent.value, sort_keys=self.__sort_keys)

            # Replace the matched id string with json formatted representation
            # of the corresponding Python object.
            json_repr = json_repr.replace(
                            '"{}"'.format(format_spec.format(id)), json_obj_repr)

        return json_repr


#定义一套缩写命名规则。两个单词取第一个单词首字母，第二个单词第一第二字母。三个单词取各首字母。
def create_abbreviation(bug_type):
    words = bug_type.split()
    if len(words) == 2:
        abbreviation = words[0][0] + words[1][:2].upper()
    elif len(words) == 3:
        abbreviation = ''.join([word[0] for word in words]).upper()
    else:
        abbreviation = bug_type[:3].upper()

    return abbreviation


def SingleBug(InferOutJson):
    # infer_output folder exists, then delete it
    if os.path.exists(infer_output):
        os.system("rm -rf " + infer_output)
    
    # create infer_output
    os.mkdir(infer_output)

    bug_loc = []
    json_arr = []
    # storage path for processed reports
    infer_report_path = InferOutJson

    # open the report.json
    with open(infer_report_path) as f:
        total_bug_info = json.load(f)
        tid = 1
        aaa = 0 
        for each_bug in total_bug_info:
            '''
            if "src/main.c" in each_bug['file']:
                continue
            if each_bug['file'].startswith("/home/koral/zephyrproject/modules"):
                continue
            if "Buffer Overrun" in each_bug['bug_type_hum']:
                continue
            if "Null Dereference" in each_bug['bug_type_hum']:
                aaa += 1
                print(aaa)
            '''
            bug_dict = {}
            bug_dict['bug_type'] = each_bug['bug_type_hum']
            bug_dict['line'] = each_bug['line']
            bug_dict['column'] = each_bug['column']
            bug_dict['procedure'] = each_bug['procedure']
            bug_dict['file'] = each_bug['file']
            bug_dict['qualifier'] = {}
            bug_dict['qualifier']["Infer"] = each_bug['qualifier']
            bug_dict['Trace'] = []
            
            for each_node in each_bug['bug_trace']:
                tmp_dict = {}
                tmp_dict['filename'] = each_node['filename']
                tmp_dict['line_number'] = each_node['line_number']
                tmp_dict['column_number'] = each_node['column_number']
                tmp_dict['description'] = each_node['description']
                bug_dict['Trace'].append(NoIndent(tmp_dict))

            # 进行文件的命名。序号从0001开始。
            abbreviation = create_abbreviation(bug_dict['bug_type'])
            file_name = f"Bug_{tid:04}_{abbreviation}.json"
                
            # write to new json file: infer_output + str(tid) + '_' + each_bug['bug_type_hum'].replace(' ','') + ".json"
            with open(infer_output + file_name, 'w+') as f:
                # indent only first level
                json_list = json.dumps(bug_dict, indent=4, cls=MyEncoder)
                f.write(json_list)
            tid += 1


def main(argv: List[str]) -> None:
    # set logging.INFO rather than logging.DEBUG
    logging.basicConfig(level=logging.INFO)

    # Parse the command line arguments
    InferOutfolder = parse_args(argv)

    # Convert bugs to single bug
    SingleBug(InferOutfolder)


def parse_args(argv: List[str]) -> argparse.Namespace:
    # Parse the command line arguments using the getopt module
    try:
        opts, args = getopt.getopt(argv, "hf:", ["help", "file="])

    except getopt.GetoptError:
        print('Error: main.py -f <file>')
        sys.exit(2)

    InferOutfolder = ""

    # Process the options list into elements of a list
    # Parse command line arguments
    for opt, arg in opts:
        if opt in ("-h", "--help"):
            print('main.py -f <file>')
            sys.exit()
        elif opt in ("-f", "--file"):
            InferOutfolder = arg
    
    # Check if the InferOutfolder is specified
    if InferOutfolder == "":
        print('Error: -f is not specified, or the string is not specified')
        print('Tips: Using -h to view help')
        sys.exit(2)

    # Print the arguments list, which contains all arguments that don't start with '-' or '--'
    for i in range(0, len(args)):
        print('Argument %s is: %s' % (i + 1, args[i]))

    return InferOutfolder


if __name__ == "__main__":
    starttime = datetime.datetime.now()
    main(sys.argv[1:])
    endtime = datetime.datetime.now()
    print("\nstart time: ", starttime)
    print("end time: ", endtime)
    print("@@@ Finished @@@")
