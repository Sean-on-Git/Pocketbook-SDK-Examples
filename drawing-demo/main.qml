import QtQuick 2.8
import QtQuick.Window 2.2
import QtQuick.Layouts 1.1
import com.pocketbook.examples 1.0

Window {
    visible: true
    width: ScreenSizeProvider.screenWidth
    height: ScreenSizeProvider.screenHeight

    ColumnLayout {
        anchors.fill: parent
        spacing: 1
        RowLayout {
            Layout.fillWidth: true
            Layout.maximumHeight: 100
            spacing: 0
            TextButton {
                Layout.fillWidth: true
                Layout.fillHeight: true
                text: "Close"
                font.pointSize: 8
                font.bold: true
                border.width: 1
                onAction: {
                    painterController.close();
                }
            }
            TextButton {
                id: stopBtn
                Layout.fillWidth: true
                Layout.fillHeight: true
                text: "Stop painting"
                font.pointSize: 8
                font.bold: true
                border.width: 1
                state: "Disabled"
                onAction: {
                    painterController.stop();
                    state = "Disabled";
                    startBtn.state = "Normal";
                }
            }
            TextButton {
                id: startBtn
                Layout.fillWidth: true
                Layout.fillHeight: true
                text: "Start painting"
                font.pointSize: 8
                font.bold: true
                border.width: 1
                onAction: {
                    painterController.start();
                    state = "Disabled";
                    stopBtn.state = "Normal";
                }
            }
        }
        RowLayout {
            Layout.fillWidth: true
            Layout.maximumHeight: 100
            spacing: 0
            TextButton {
                id: clearBtn
                Layout.fillWidth: true
                Layout.fillHeight: true
                text: "Clear"
                font.pointSize: 8
                font.bold: true
                border.width: 1
                onAction: {
                    painterController.clear();
                }
            }
            TextButton {
                id: splineBtn
                Layout.fillWidth: true
                Layout.fillHeight: true
                text: painterController.enableSpline ? "CubicSpline On" : "CubicSpline Off"
                font.pointSize: 8
                font.bold: true
                border.width: 1
                onAction: {
                    painterController.enableSpline = !painterController.enableSpline;
                }
            }
        }
        Item {
            Layout.fillWidth: true
            Layout.fillHeight: true
            onWidthChanged: {
                painterController.width = width;
            }
            onHeightChanged: {
                painterController.height = height;
            }
            onYChanged: {
                painterController.topOffset = y;
            }
        }
    }
}
