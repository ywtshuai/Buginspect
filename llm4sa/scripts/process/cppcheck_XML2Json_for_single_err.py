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
import glob
from typing import List
from _ctypes import PyObj_FromPtr

cppcheck_output = "/cppcheck_output/"

Bug_Type = ['toomanyconfigs',
            'comparePointers',
            'syntaxError',
            'unknownMacro',
            'preprocessorErrorDirective',
            'autoVariables',
            'integerOverflow',
            'invalidFunctionArg',
            'unknownEvaluationOrder',
            'pointerSize',
            'identicalConditionAfterEarlyExit',
            'invalidPrintfArgType_sint',
            'internalAstError',
            'duplicateAssignExpression',
            'constStatement',
            'shiftTooManyBits',
            'selfAssignment',
            'uninitMemberVar',
            'va_list_usedBeforeStarted',
            'integerOverflowCond',
            'objectIndex',
            'invalidTestForOverflow',
            'missingReturn',
            'uselessAssignmentPtrArg',
            'returnDanglingLifetime',
            'invalidPrintfArgType_uint',
            'argumentSize',
            'allocaCalled',
            'danglingLifetime',
            'danglingTemporaryLifetime',
            'duplicateExpression',
            'nullPointerArithmetic',
            'ignoredReturnValue',
            'identicalInnerCondition',
            'signConversion',
            'incorrectLogicOperator',
            'clarifyStatement',
            'va_end_missing',
            'invalidScanfArgType_int',
            'pointerAdditionResultNotNull',
            'nullPointerArithmeticRedundantCheck',
            'overlappingWriteFunction',
            'sizeofwithnumericparameter',
            'invalidscanf',
            'invalidLifetime',
            'funcArgOrderDifferent',
            'sprintfOverlappingData',
            'oppositeInnerCondition',
            'sizeofDivisionMemfunc'
            ]

Cared_Type = ['arrayIndexOutOfBounds', 
              'arrayIndexOutOfBoundsCond', 
              'bufferAccessOutOfBounds', 
              'zerodiv',
              'memleak', 
              'memleakOnRealloc', 
              'deallocuse',
              # CWE415
              'doubleFree',
              # CWE415
              'deallocDealloc',
              'uninitvar',
              'uninitdata', 
              'uninitStructMember',
              'legacyUninitvar',
              'nullPointer', 
              'negativeArraySize'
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


def load_json(xml_path):
    # 获取xml文件
    with open(xml_path, 'r', encoding='utf-8') as f:
        # 读取xml文件内容
        xml_str = f.read()
        # 将读取的xml内容转为json
        jsonf = xmltodict.parse(xml_str)
        return jsonf


#函数命名映射库
def map_bug_type(bug_type):
    bug_type_mapping = {
        "CWE-121": "Buffer Overflow", "CWE-122": "Buffer Overflow", "CWE-124": "Buffer Overflow",
        "CWE-125": "Buffer Overflow", "CWE-126": "Buffer Overflow", "CWE-127": "Buffer Overflow",
        "CWE-369": "Divide By Zero",
        "CWE-401": "Memory Leak",
        "CWE-415": "Double Free",
        "CWE-416": "Use After Free",
        "CWE-457": "Uninitialized Variable", "CWE-824": "Uninitialized Variable",
        "CWE-476": "Null Pointer Dereference", "CWE-690": "Null Pointer Dereference",
        "Stack-based Buffer Overflow": "Buffer Overflow", "Heap-based Buffer Overflow": "Buffer Overflow",
        "Buffer Underwrite": "Buffer Overflow", "Out-of-bounds Read": "Buffer Overflow",
        "Buffer Over-read": "Buffer Overflow", "Buffer Under-read": "Buffer Overflow"
    }
    if bug_type not in bug_type_mapping:
        return None
    
    return bug_type_mapping.get(bug_type, bug_type)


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


def output_each_bug(json_data, ProjectPath):
    # cppcheck_output folder exists, then delete it
    if os.path.exists(ProjectPath + cppcheck_output):
        os.system("rm -rf " + ProjectPath + cppcheck_output)
    
    # create cppcheck_output
    os.mkdir(ProjectPath + cppcheck_output)

    if json_data['results']['errors'] == None:
        return

    bid = 1
    for each_bug in json_data['results']['errors']['error']:
        try:
            if each_bug['@id'] in Bug_Type:
                continue
        except:
            pass

        if isinstance(json_data['results']['errors']['error'], dict):
            each_bug = json_data['results']['errors']['error']

        bug_dict = {}
        
        bug_dict['bug_type'] = each_bug['@id']
        bug_type_id = ""
        if '@cwe' in each_bug:
            cwe_info = each_bug['@cwe']
            bug_type_id = f"CWE-{cwe_info}"
            if map_bug_type(bug_type_id) == None:
                bug_dict['bug_type'] = each_bug['@id']
            else:
                bug_dict['bug_type'] = map_bug_type(bug_type_id)
        else:
            if map_bug_type(bug_type_id) == None:
                bug_dict['bug_type'] = each_bug['@id']
            else:
                bug_dict['bug_type'] = map_bug_type(each_bug['@id'])

        print("=============================")
        print(each_bug)
        if type(each_bug['location']) == list:
            bug_dict['line'] = int(each_bug['location'][0]['@line'])
            bug_dict['column'] = int(each_bug['location'][0]['@column'])
            bug_dict['procedure'] = ""
            bug_dict['file'] = each_bug['location'][0]['@file']
        else:
            bug_dict['line'] = int(each_bug['location']['@line'])
            bug_dict['column'] = int(each_bug['location']['@column'])
            bug_dict['procedure'] = ""
            bug_dict['file'] = each_bug['location']['@file']
        bug_dict['qualifier'] = {}
        bug_dict['qualifier']["Cppcheck"] = each_bug['@msg']
        bug_dict['Trace'] = []
        
        if type(each_bug['location']) == list:
            for each_node in each_bug['location']:
                tmp_dict = {}
                tmp_dict['filename'] = each_node['@file']
                tmp_dict['line_number'] = int(each_node['@line'])
                tmp_dict['column_number'] = int(each_node['@column'])
                tmp_dict['description'] = ""
                bug_dict['Trace'].append(NoIndent(tmp_dict))
        else:
            tmp_dict = {}
            tmp_dict['filename'] = each_bug['location']['@file']
            tmp_dict['line_number'] = int(each_bug['location']['@line'])
            tmp_dict['column_number'] = int(each_bug['location']['@column'])
            if each_bug['location'].get('@info') != None:
                tmp_dict['description'] = each_bug['location']['@info']
            else:
                tmp_dict['description'] = ""
            bug_dict['Trace'].append(NoIndent(tmp_dict))

        # format json output
        bugstr = json.dumps(bug_dict, indent=4, cls=MyEncoder)
        
        # 进行文件的命名。序号从0001开始。
        abbreviation = create_abbreviation(bug_dict['bug_type'])
        file_name = f"Bug_{bid:04}_{abbreviation}.json"

        # write file: ProjectPath + cppcheck_output + str(bid) + '_' + each_bug['@id'] + ".json"
        with open(ProjectPath + cppcheck_output + file_name, 'w', encoding='utf-8') as f:
            f.write(bugstr)
        bid += 1
        if isinstance(json_data['results']['errors']['error'], dict):
            break


def main(argv: List[str]) -> None:
    # set logging.INFO rather than logging.DEBUG
    logging.basicConfig(level=logging.INFO)

    # Parse the command line arguments
    fileXml, ProjectPath = parse_args(argv)
    
    # Convert XML to JSON
    json_data = load_json(fileXml)
    
    # output each bug into a single file
    output_each_bug(json_data, ProjectPath)

    # End
    

def parse_args(argv: List[str]) -> argparse.Namespace:
    # Parse the command line arguments using the getopt module
    try:
        opts, args = getopt.getopt(argv, "hf:p:", ["help", "fileXml=", "ProjectPath="])

    except getopt.GetoptError:
        print('Error: main.py -f <fileXml> -p <ProjectPath>')
        sys.exit(2)

    fileXml = ""
    ProjectPath = ""

    # Process the options list into elements of a list
    # Parse command line arguments
    for opt, arg in opts:
        if opt in ("-h", "--help"):
            print('main.py -f <fileXml> -p <ProjectPath>')
            sys.exit()
        elif opt in ("-f", "--fileXml"):
            fileXml = arg
        elif opt in ("-p", "--ProjectPath"):
            ProjectPath = arg
    
    # Check if the fileXml is specified
    if fileXml == "":
        print('Error: -f is not specified, or the string is not specified')
        print('Tips: Using -h to view help')
        sys.exit(2)

    # Check if the ProjectPath is specified
    if ProjectPath == "":
        print('Error: -p is not specified, or the string is not specified')
        print('Tips: Using -h to view help')
        sys.exit(2)

    # Print the arguments list, which contains all arguments that don't start with '-' or '--'
    for i in range(0, len(args)):
        print('Argument %s is: %s' % (i + 1, args[i]))

    return fileXml, ProjectPath


if __name__ == "__main__":
    starttime = datetime.datetime.now()
    main(sys.argv[1:])
    endtime = datetime.datetime.now()
    print("\nstart time: ", starttime)
    print("end time: ", endtime)
    print("@@@ Finished @@@")
