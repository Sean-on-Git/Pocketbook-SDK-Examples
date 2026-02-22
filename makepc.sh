#!/bin/sh

set -ex

if [ -z "$PB_SDK_CFG" ]; then
    echo -en "\033[0;31m Environment variable PB_SDK_CFG is not set\n \033[0m"
    exit 1
fi

SDK_DIR=`dirname $PB_SDK_CFG`
SCRIPT_FILE=`readlink -f ${0}`
PROJECT_DIR=`dirname ${SCRIPT_FILE}`
PROJECT_FILE=${PROJECT_DIR}/examples.pro
OUTPUT_DIR=build/x86
CPU_COUNT=`cat /proc/cpuinfo | grep processor | wc -l`
QMAKE_BIN=${SDK_DIR}/usr/local/qt6/bin/qmake
[ -x ${QMAKE_BIN} ] || QMAKE_BIN=${SDK_DIR}/local/qt6/bin/qmake

mkdir -p ${OUTPUT_DIR}
cd ${OUTPUT_DIR}

${QMAKE_BIN} PLATFORM=linux ${PROJECT_FILE}
make -j ${CPU_COUNT:-1} 

# link system to all subdirs
cd browser-minimal && link_system && cd ..
cd qml_test && link_system && cd ..
cd orientation && link_system && cd ..
cd drawing-demo && link_system && cd ..
cd qml-test-qtquickcontrols2 && link_system && cd ..

cd ..
