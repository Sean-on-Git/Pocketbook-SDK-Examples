#/bin/sh
call_remote() {
    echo -e "\e[101m$1\e[0m"
    ssh root@192.168.205.1 "$1"
}

./nightbuild.sh $1

SCRIPT_FILE=`readlink -f ${0}`
PROJECT_DIR=`dirname ${SCRIPT_FILE}`
PROJECT_QML_DIR_NAME=qml
OUTPUT_DIR=$PROJECT_DIR/build/arm

echo "/lib/modules/ins_usbnet.sh" | xclip
echo "note: if script hangs you need run '/lib/modules/ins_usbnet.sh' on dst device (copied to clipboard)"

call_remote "mount -o rw,remount /ebrmain"

(cd ${OUTPUT_DIR}/qml_test && tar cv qml_test.app) | ssh root@192.168.205.1 "tar xv -C /ebrmain/bin"
(cd ${OUTPUT_DIR}/qml-test-qtquickcontrols2 && tar cv qml-test-qtquickcontrols2.app) | ssh root@192.168.205.1 "tar xv -C /ebrmain/bin"
(cd ${OUTPUT_DIR}/browser-minimal && tar cv browser-minimal.app) | ssh root@192.168.205.1 "tar xv -C /ebrmain/bin"
(cd ${OUTPUT_DIR}/orientation && tar cv orientation.app) | ssh root@192.168.205.1 "tar xv -C /ebrmain/bin"

call_remote "chmod +x /ebrmain/bin/qml_test.app"
call_remote "chmod +x /ebrmain/bin/qml-test-qtquickcontrols2.app"
call_remote "chmod +x /ebrmain/bin/browser-minimal.app"
call_remote "chmod +x /ebrmain/bin/orientation.app"

call_remote "killall -9 qml_test.app"
call_remote "killall -9 qml-test-qtquickcontrols2.app"
call_remote "killall -9 browser-minimal.app"
call_remote "killall -9 orientation.app"
