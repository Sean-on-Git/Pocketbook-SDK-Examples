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
        Text {
            text: qsTr('Orientation example')
            Layout.alignment: Qt.AlignHCenter
        }

        Text {
            text: qsTr('Please rotate device to change orientation')
            Layout.alignment: Qt.AlignHCenter
            font {
                italic: true
                pointSize: 6
            }
        }

        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: 1
            color: 'black'
        }

        Item {
            Layout.fillWidth: true
            Layout.fillHeight: true
            Text {
                anchors.centerIn: parent
                text: {
                    switch(orientationController.orientation) {
                    case OrientationController.Portrait: return 'Portrait'
                    case OrientationController.Landscape: return 'Landscape'
                    case OrientationController.InvertedLandscape: return 'Inverted landscape'
                    case OrientationController.InvertedPortrait: return 'Inverted portrait'
                    }
                }
            }
        }
    }
}
