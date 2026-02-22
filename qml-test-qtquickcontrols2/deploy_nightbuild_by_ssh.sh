#/bin/sh

call_remote() {
    echo -e "\e[101m$1\e[0m"
    ssh root@192.168.205.1 "$1"
}

SCRIPT_FILE=`readlink -f ${0}`
PROJECT_DIR=`dirname ${SCRIPT_FILE}`
OUTPUT_DIR=output-nightbuild
DESTINATION_DIR=/mnt/ext1/applications

(cd output-nightbuild && tar cv -C $PROJECT_DIR/$OUTPUT_DIR qml-test-qtquickcontrols2) | ssh root@192.168.205.1 "tar xv -C ${DESTINATION_DIR}"
call_remote "mv /mnt/ext1/applications/qml-test-qtquickcontrols2 /mnt/ext1/applications/qml-test-qtquickcontrols2.app"
#(cd images && tar cv .) | ssh root@192.168.205.1 "tar xv -C ${DESTINATION_DIR}"
