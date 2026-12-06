#!/usr/bin/env python3
# -*- coding: UTF-8 -*-

import os, sys
import re
import argparse
import getopt
import datetime
import logging
import json
import xmltodict
from plist.plist import Plist
from plist.bplist import BPlist
from _ctypes import PyObj_FromPtr
from typing import List

csa_output = "csa_output/"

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


def convertPlistToJson(plistContent):
    jsonstring = None
    if BPlist.isBinaryPlist(plistContent):
        bplist = BPlist(plistContent)
        jsonstring = bplist.getjson()
    else:
        plist = Plist(plistContent)
        jsonstring = plist.getjson()
    jsonStr = json.dumps(jsonstring, ensure_ascii=False, indent=4)
    return jsonStr


def SingleBug(plistfile_list):
    # csa_output folder exists, then delete it
    if os.path.exists(csa_output):
        os.system("rm -rf " + csa_output)
    
    # create csa_output
    os.mkdir(csa_output)

    # Traverse plist file
    tid = 1
    for each_plist_file in plistfile_list:
        with open(each_plist_file, 'rb') as f:
            fstr = f.read()
            jsonStr = convertPlistToJson(fstr)
            bug_info = json.loads(jsonStr)
            if bug_info['files'] == []:
                continue
            else:
                if len(bug_info['files']) != 1:
                    print("len(bug_info['files']) != 1:")
                    sys.exit(-2)
                this_file = bug_info['files'][0]
                for each_path in bug_info['diagnostics']:
                    bug_dict = {}
                    bug_dict['bug_type'] = each_path['type']
                    bug_dict['line'] = each_path['location']['line']
                    bug_dict['column'] = each_path['location']['col']
                    bug_dict['procedure'] = each_path['issue_context']
                    bug_dict['file'] = this_file
                    bug_dict['qualifier'] = {}
                    bug_dict['qualifier']["CSA"] = each_path['description']
                    bug_dict['Trace'] = []

                    for each_node in each_path['path']:
                        tmp_dict = {}
                        tmp_dict['filename'] = this_file
                        if each_node['kind'] == 'control':
                            continue
                        else:
                            tmp_dict['line_number'] = each_node['location']['line']
                            tmp_dict['column_number'] = each_node['location']['col']
                            tmp_dict['description'] = each_node['message']
                        bug_dict['Trace'].append(NoIndent(tmp_dict))
                    
                    # 进行文件的命名。序号从0001开始。
                    abbreviation = create_abbreviation(bug_dict['bug_type'])
                    file_name = f"Bug_{tid:04}_{abbreviation}.json"

                    # write to new json file: csa_output + str(tid) + '_' + each_path['type'].replace(' ','') + ".json"
                    with open(csa_output + file_name, 'w+') as f:
                        # indent only first level
                        json_list = json.dumps(bug_dict, indent=4, cls=MyEncoder)
                        f.write(json_list)
                    tid += 1
        
        print("next plist file:", each_plist_file)


def load_csa_report(csafolder):
    # open the last folder inside csafolder
    dirs_list = []
    dir_name = ""
    for _, dirs, _ in os.walk(csafolder):
        if len(dirs) == 0:
            break
        dirs_list.append(dirs)
    
    if dirs_list != []:
        dir_name = dirs_list[0][-1]

    if dir_name == "":
        print("Error: dir_name is empty")
        sys.exit(2)
    
    # Traverse file names
    plistfile_list = []
    for _, _, files in os.walk(csafolder + "/" + dir_name):
        for each_plist_file in files:
            plistfile_list.append(csafolder + "/" + dir_name + "/" + each_plist_file)

    return plistfile_list

    
def main(argv: List[str]) -> None:
    # set logging.INFO rather than logging.DEBUG
    logging.basicConfig(level=logging.INFO)

    # Parse the command line arguments
    csafolder = parse_args(argv)
    
    # load CSA report
    plistfile_list = load_csa_report(csafolder)

    # output each bug into a single file
    SingleBug(plistfile_list)
    
    # End
    

def parse_args(argv: List[str]) -> argparse.Namespace:
    # Parse the command line arguments using the getopt module
    try:
        opts, args = getopt.getopt(argv, "hf:", ["help", "csafolder="])

    except getopt.GetoptError:
        print('Error: main.py -f <csafolder>')
        sys.exit(2)

    csafolder = ""

    # Process the options list into elements of a list
    # Parse command line arguments
    for opt, arg in opts:
        if opt in ("-h", "--help"):
            print('main.py -f <csafolder>')
            sys.exit()
        elif opt in ("-f", "--csafolder"):
            csafolder = arg
    
    # Check if the fileXml is specified
    if csafolder == "":
        print('Error: -f is not specified, or the string is not specified')
        print('Tips: Using -h to view help')
        sys.exit(2)

    # Print the arguments list, which contains all arguments that don't start with '-' or '--'
    for i in range(0, len(args)):
        print('Argument %s is: %s' % (i + 1, args[i]))

    return csafolder


if __name__ == "__main__":
    starttime = datetime.datetime.now()
    main(sys.argv[1:])
    endtime = datetime.datetime.now()
    print("\nstart time: ", starttime)
    print("end time: ", endtime)
    print("@@@ Finished @@@")