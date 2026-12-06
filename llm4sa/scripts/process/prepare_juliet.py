#!/bin/python3
import getopt
import logging
import os, shutil, subprocess, sys
from glob import glob
from datetime import datetime
from typing import List


EXTRA_ARG = " "

GCC = 'gcc'
GPP = 'g++'
CLANG = 'clang'
CLANGPP = 'clang++'

compilers = {
    'gcc-0': [GCC, GPP, '-O0']
}


def auto_process(cwe_path, cc, cxx, arg):
    makefile = os.path.join(cwe_path, "Makefile")
    if os.path.exists(makefile+'_backup'):
        shutil.copy(makefile+'_backup', makefile)
    if not os.path.exists(makefile):
        shutil.copy(os.path.join(juliet_src, '../utils/Makefile'), makefile)
    shutil.copy(makefile, makefile+'_backup')
    with open(makefile, 'r') as f:
        data = f.read()
    data = data.replace('/usr/bin/gcc', cc)
    data = data.replace('/usr/bin/g++', cxx)
    data = data.replace('LFLAGS=', 'LFLAGS= ' + arg + EXTRA_ARG + ' ')
    data = data.replace('FILTER_OUT=', 'FILTER_OUT=$(wildcard CWE*rand*.c*) ')
    data = data.replace('-o $(TARGET)', '-o $(TARGET) $(LFLAGS)')
    with open(makefile, 'w') as f:
        f.write(data)
    process = subprocess.run(['make', 'clean'], cwd=cwe_path, capture_output=True)
    if process.returncode != 0:
        with open('./tmp/{}.log'.format(cwe_path.split('/')[-1]), 'w') as f:
            f.write(f"Error when `make clean` in {cwe_path}")
        return 0

    return 0


def process_cwe(cwe, cc, cxx, arg):
    cwe_paths = glob(os.path.join(output_folder, "testcases", cwe, "s*"))
    if len(cwe_paths) == 0 or not os.path.isdir(cwe_paths[0]):
        cwe_paths = [os.path.join(output_folder, "testcases", cwe)]
    for cwe_path in cwe_paths:
        auto_process(cwe_path, cc, cxx, arg)


def parse_pargs(argv: List[str]):
    try:
        opts, _ = getopt.getopt(argv[1:], "s:o:", ["source=", "output"])

        juliet_source_folder = ""
        preprocess_output_folder = "output"

        for opt, arg in opts:
            if opt in ("-s", "--juliet-source-folder"):
                juliet_source_folder = arg if os.path.isabs(arg) else \
                    os.path.join(os.path.dirname(__file__), os.path.realpath(arg))
            if opt in ("-o", "--output-folder"):
                preprocess_output_folder = arg if os.path.isabs(arg) else \
                    os.path.join(os.path.dirname(__file__), os.path.realpath(arg))

        if juliet_source_folder == "":
            logging.error("-s is not specified, or the string not specified")
            sys.exit(2)

        return juliet_source_folder, preprocess_output_folder
    except getopt.GetoptError as err:
        logging.error("%s" % err)
        sys.exit(1)


if __name__ == '__main__':

    cwe_list = [
            "CWE121_Stack_Based_Buffer_Overflow",
            "CWE122_Heap_Based_Buffer_Overflow",
            "CWE369_Divide_by_Zero",
            "CWE401_Memory_Leak",
            "CWE416_Use_After_Free",
            "CWE457_Use_of_Uninitialized_Variable",
            "CWE476_NULL_Pointer_Dereference",
            "CWE758_Undefined_Behavior"
    ]

    juliet_src, output_folder = parse_pargs(sys.argv)

    for comp in compilers:
        if not os.path.exists(output_folder):
            os.makedirs(output_folder)
        shutil.copy(os.path.join(juliet_src, 'Makefile'), output_folder)
        shutil.copytree(os.path.join(juliet_src, 'testcasesupport'),
                        os.path.join(output_folder, "testcasesupport"), dirs_exist_ok=True)
        for cwe in cwe_list:
            print(f'{datetime.now()}, Preprocess {cwe} ...')
            if not os.path.exists(os.path.join(output_folder, 'testcases')):
                os.makedirs(os.path.join(output_folder, 'testcases'))
            shutil.copytree(os.path.join(juliet_src, 'testcases', cwe), os.path.join(output_folder, 'testcases', cwe),
                            dirs_exist_ok=True)
            process_cwe(cwe, compilers[comp][0], compilers[comp][1], compilers[comp][2])

