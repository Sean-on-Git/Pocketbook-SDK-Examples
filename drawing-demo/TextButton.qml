import QtQuick 2.0

Rectangle {
    id: btn
    property string text
    property alias font: txt.font
    property alias horizontalAlignment: txt.horizontalAlignment
    state: "Normal"
    signal action
    states: [
        State {
            name: "Normal"
            PropertyChanges { target: txt; color: "black" }
            PropertyChanges { target: btn; color: "white" }

        },
        State {
            name: "Pressed"
            PropertyChanges { target: txt; color: "white"}
            PropertyChanges { target: btn; color: "black" }
        },
        State {
            name: "Disabled"
            PropertyChanges { target: txt; color: "gray" }
            PropertyChanges { target: btn; color: "white" }
        }
    ]

    Timer {
        id: release_timer
        interval: 200
        repeat: false
        running: false
        onTriggered: {
            btn.state = "Normal"
            btn.action()
        }
        function stopIfRunning() {
            if (running) {
                stop()
                btn.state = "Normal"
                btn.action()
            }
        }
    }

    Text {
        anchors.left: btn.left
        anchors.top: btn.top
        anchors.bottom: btn.bottom
        anchors.right: btn.right
        id: txt
        text: btn.text
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
        wrapMode: Text.WrapAtWordBoundaryOrAnywhere
        clip: true
        elide: Text.ElideRight
    }

    MouseArea {
        property double pressTime: 0
        anchors.fill: btn
        onPressed: {
            if (btn.state != "Disabled") {
                btn.state = "Pressed"
                release_timer.stopIfRunning()
                pressTime = new Date().getTime()
            }
        }
        onReleased: {
            if (btn.state != "Disabled") {
                if (new Date().getTime() - pressTime < 200) {
                    release_timer.start()
                } else {
                    btn.state = "Normal"
                    btn.action()
                }
            }
        }
        onCanceled: {
            if (btn.state != "Disabled") {
                btn.state = "Normal"
                release_timer.stopIfRunning()
            }
        }
        onExited: {
            if (btn.state != "Disabled") {
                if (!release_timer.running) {
                    btn.state = "Normal"
                }
            }
        }
    }
}

