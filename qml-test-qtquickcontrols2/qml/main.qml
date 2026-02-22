import QtQuick 2.12
import QtQuick.Controls 2.12
import QtQuick.Layouts 1.12
import QtQml.Models 2.12

ApplicationWindow {
    visible: true
    width: LocalDeviceInfoProvider.screenWidth
    height: LocalDeviceInfoProvider.screenHeight// - LocalDeviceInfoProvider.panelHeight

    menuBar: MenuBar {
        Menu {
            title: qsTr("&File")
            Action { text: qsTr("&New...") }
            Action { text: qsTr("&Open...") }
            Action { text: qsTr("&Save") }
            Action { text: qsTr("Save &As...") }
            MenuSeparator { }
            Action { text: qsTr("&Quit") }
        }
        Menu {
            title: qsTr("&Edit")
            Action { text: qsTr("Cu&t") }
            Action { text: qsTr("&Copy") }
            Action { text: qsTr("&Paste") }
        }
        Menu {
            title: qsTr("&Help")
            Action {
                text: qsTr("&About")
                onTriggered: () => {
                                 dialog.visible = true
                             }
            }
        }
    }

    Dialog {
        id: dialog
        title: "Title"
        modal: true
        standardButtons: Dialog.Ok
    }

    MouseArea {
        anchors.fill: parent
        acceptedButtons: Qt.LeftButton
        onPressAndHold: {
            contextMenu.popup()
        }

        Menu {
            id: contextMenu
            MenuItem { text: "Cut" }
            MenuItem { text: "Copy" }
            MenuItem { text: "Paste" }
        }
    }

    ColumnLayout {
        anchors.horizontalCenter: parent.horizontalCenter
        spacing: 20

        TextField {
            placeholderText: qsTr("Enter name")
            Layout.fillWidth: true
        }

        Tumbler {
            model: 5
            onMovingChanged: () => {
                                 let coords = mapToGlobal(0,0)
                                 LocalDeviceInfoProvider.enterA2onFlick(coords.x, coords.y, width, height)
                             }
            Layout.alignment: Qt.AlignHCenter
        }

        SpinBox {
            value: 50
            Layout.fillWidth: true
        }

        Switch {
            text: qsTr("Bluetooth")
            Layout.fillWidth: true
            Layout.alignment: Qt.AlignHCenter
        }

        Slider {
            from: 1
            value: 25
            to: 100
            Layout.fillWidth: true
        }

        RangeSlider {
            from: 1
            to: 100
            first.value: 25
            second.value: 75
            Layout.fillWidth: true
        }

        ProgressBar {
            value: 0.5
            Layout.fillWidth: true
        }

        RowLayout {
            Button {
                text: "Ok"
                onClicked: () => {
                               label.text = "Ok pressed"
                           }
            }
            Button {
                text: "Cancel"
                onClicked: () => {
                               label.text = "Cancel pressed"
                           }
            }
            RoundButton {
                text: "\u2713" // Unicode Character 'CHECK MARK'
                onClicked: () => {
                               label.text = "RoundButton pressed"
                           }
            }
            Label {
                id: label
                text: "Nothing pressed"
            }
        }
    }
}
