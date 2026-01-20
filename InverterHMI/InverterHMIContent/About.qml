import QtQuick 6.8
import QtQuick.Controls 6.8
import QtQuick.Layouts 6.8

ViewPage {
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
            text: qsTr("Version 1.0.0")
            font.pixelSize: 16
            horizontalAlignment: Text.AlignHCenter
            Layout.alignment: Qt.AlignHCenter
        }

        Label {
            text: qsTr("Developed by Your Name")
            font.pixelSize: 16
            horizontalAlignment: Text.AlignHCenter
            Layout.alignment: Qt.AlignHCenter
        }

        Label {
            text: qsTr("This application monitors and displays inverter data in real-time.")
            wrapMode: Text.WordWrap
            horizontalAlignment: Text.AlignHCenter
            Layout.alignment: Qt.AlignHCenter
        }


        Button {
            text: qsTr("Back")
            Layout.alignment: Qt.AlignHCenter
            onClicked: {
                console.log("About::back: clicked");
                aboutPage.requestPop("About.qml");
            }
        }

    }
}

