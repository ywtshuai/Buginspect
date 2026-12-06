#!/bin/bash

# For Mac
if [ $(command uname) == "Darwin" ]; then
	if ! [ -x "$(command -v greadlink)"  ]; then
		brew install coreutils
	fi
	BIN_PATH=$(greadlink -f "$0")
	ROOT_DIR=$(dirname $(dirname $(dirname $BIN_PATH)))
# For Linux
else
	BIN_PATH=$(readlink -f "$0")
	ROOT_DIR=$(dirname $(dirname $(dirname $BIN_PATH)))
fi

set -euxo pipefail

# For Mac
if [ $(command uname) == "Darwin" ]; then
    if ! [ -d "${ROOT_DIR}/clang+llvm"  ]; then
        ${ROOT_DIR}/scripts/requires/get_llvm.sh
    fi
# For Linux
else
    if ! [ -d "${ROOT_DIR}/clang+llvm"  ]; then
        ${ROOT_DIR}/scripts/requires/get_llvm.sh
    fi
fi

export ROOT_DIR=${ROOT_DIR}
export PATH=${ROOT_DIR}/clang+llvm/bin:$PATH
export LD_LIBRARY_PATH=${ROOT_DIR}/clang+llvm/lib${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}
export CC=clang
export CXX=clang++

# get source code of cppcheck
cd ${ROOT_DIR}/src/
if ! [ -d "${ROOT_DIR}/src/infer-linux64-v1.1.0"  ]; then
    wget -c https://github.com/facebook/infer/releases/download/v1.1.0/infer-linux64-v1.1.0.tar.xz --no-check-certificate
    tar -xvf infer-linux64-v1.1.0.tar.xz
    rm -f infer-linux64-v1.1.0.tar.xz
fi

# install cppcheck
cd infer-linux64-v1.1.0
source ${ROOT_DIR}/scripts/requires/init_env.sh

echo "Installation completed. Everything's fine!"
echo "Please check `infer --version`"
