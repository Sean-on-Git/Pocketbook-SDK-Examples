#!/bin/bash

. ../../env_set.sh >/dev/null

export FRSCSDK_DIR=$TOOLCHAIN_PATH
export PB_SYSROOT=$TOOLCHAIN_PATH/$TOOLCHAIN_PREFIX/sysroot/

QMAKE_BIN=$TOOLCHAIN_PATH/$TOOLCHAIN_PREFIX/sysroot/usr/qt5/bin/qmake
SRC_DIR=`pwd`
OUTPUT_DIR=`pwd`/build/arm

mkdir -p $OUTPUT_DIR
cd $OUTPUT_DIR

CMAKE_BUILD_TYPE=release
if [[ "$1" == "--debug" ]]; then
	CMAKE_BUILD_TYPE=debug
fi

$QMAKE_BIN \
	PLATFORM=arm \
	CONFIG+=$CMAKE_BUILD_TYPE \
	$SRC_DIR/examples.pro || exit 1

make -j ${PB_CPU_COUNT:-1}  || exit 1

cp $SRC_DIR/plugin/qml/qmldir ${OUTPUT_DIR}/plugin

cd $OUTPUT_DIR

make install

