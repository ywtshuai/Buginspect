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
# if [ $(command uname) == "Darwin" ]; then
#    if ! [ -d "${ROOT_DIR}/clang+llvm"  ]; then
#        ${ROOT_DIR}/scripts/requires/get_llvm.sh
#    fi
# For Linux
# else
#    if ! [ -d "${ROOT_DIR}/clang+llvm"  ]; then
#        ${ROOT_DIR}/scripts/requires/get_llvm.sh
#    fi
# fi

export ROOT_DIR=${ROOT_DIR}
export PATH=${ROOT_DIR}/clang+llvm/bin:$PATH
export LD_LIBRARY_PATH=${ROOT_DIR}/clang+llvm/lib${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}
#export CC=clang
#export CXX=clang++

# get source code of cppcheck
cd ${ROOT_DIR}/src/
if ! [ -d "${ROOT_DIR}/src/cppcheck-2.9"  ]; then
    wget -c https://github.com/danmar/cppcheck/archive/refs/tags/2.9.tar.gz -O cppcheck-2.9.tar.gz --no-check-certificate
    tar -zxvf cppcheck-2.9.tar.gz
    rm -f cppcheck-2.9.tar.gz
fi

# install cppcheck
cd cppcheck-2.9
rm -rf build
mkdir build
cd build
cmake ..
cmake --build .
sudo make install

echo "Installation completed. Everything's fine!"
echo "Please check `cppcheck --version`"
