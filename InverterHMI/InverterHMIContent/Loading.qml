import QtQuick 6.8
import QtQuick.Controls 6.8
import QtQuick.Layouts 6.8

Page {
    title: "Loading"
    id: loadingScreen
    //visible: true

    Rectangle {
        anchors.fill: parent
        color: "#00000088"

        Column {
            spacing: 10
            anchors.centerIn: parent  // centrowanie pionowo i poziomo

            BusyIndicator {
                running: true
                width: 40
                height: 40
                anchors.horizontalCenter: parent.horizontalCenter
            }

            Text {
                text: "Loading..."
                font.pixelSize: 18
                anchors.horizontalCenter: parent.horizontalCenter
            }
        }
    }
}

