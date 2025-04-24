import QtQuick 6.8
import QtQuick.Controls 6.8
import QtQuick.Layouts 6.8

Page {
    id: aboutPage
    title: "About"

    ColumnLayout {
        anchors.centerIn: parent
        spacing: 20
        width: parent.width * 0.8

        Label {
            text: "Inverter Monitor"
            font.pixelSize: 28
            font.bold: true
            horizontalAlignment: Text.AlignHCenter
            Layout.alignment: Qt.AlignHCenter
        }

        Label {
            text: "Version 1.0.0"
            font.pixelSize: 16
            horizontalAlignment: Text.AlignHCenter
            Layout.alignment: Qt.AlignHCenter
        }

        Label {
            text: "Developed by Your Name"
            font.pixelSize: 16
            horizontalAlignment: Text.AlignHCenter
            Layout.alignment: Qt.AlignHCenter
        }

        Label {
            text: "This application monitors and displays inverter data in real-time."
            wrapMode: Text.WordWrap
            horizontalAlignment: Text.AlignHCenter
            Layout.alignment: Qt.AlignHCenter
        }

        /*
        Button {
            text: "Back"
            Layout.alignment: Qt.AlignHCenter
            onClicked: {
                // Navigate back, or signal if needed
                if (aboutPage.StackView) {
                    aboutPage.StackView.pop()
                }
            }
        }
        */
    }
}

