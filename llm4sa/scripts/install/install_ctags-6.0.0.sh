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
if ! [ -d "${ROOT_DIR}/src/ctags-6.0.0"  ]; then
    wget -c https://github.com/universal-ctags/ctags/archive/refs/tags/p6.0.20230806.0.tar.gz -O ctags-6.0.0.tar.gz --no-check-certificate
    tar -zxvf ctags-6.0.0.tar.gz
    rm -f ctags-6.0.0.tar.gz
fi

# install ctags
mv ctags-p6.0.20230806.0 ctags-6.0.0
cd ctags-6.0.0
./autogen.sh
./configure --enable-json # --prefix=/where/you/want # defaults to /usr/local
make
sudo make install # may require extra privileges depending on where to install

echo "Installation completed. Everything's fine!"
echo "Please check `ctags --version`"
