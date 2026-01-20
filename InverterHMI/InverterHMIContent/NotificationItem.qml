import QtQuick
import QtQuick.Controls

Rectangle {
    id: root
    property string message: ""
    property string level: "info"  // "info", "warning", "error"
    property int duration: 3000

    width: 300
    // Calculate height from the content (e.g., msgText) plus margins,
    // ensuring a minimum height of 50 pixels.
    height: Math.max(msgText.implicitHeight + 24, 50)
    radius: 10
    border.width: 1
    color: {
        switch (level) {
            case "warning": return "#f9a825";  // amber
            case "error": return "#d32f2f";    // red
            default: return "#323232";         // default info gray
        }
    }
    border.color: "#555"
    opacity: 0
    Behavior on opacity { NumberAnimation { duration: 200 } }

    Button {
        id: closeButton
        text: "×"
        font.pixelSize: 14
        width: 24
        height: 24
        anchors.top: parent.top
        anchors.right: parent.right
        anchors.topMargin: 4
        anchors.rightMargin: 4
        background: Rectangle {
            color: "transparent"
        }
        contentItem: Text {
                text: closeButton.text
                font: closeButton.font
                color: "white"  // <-- Set your desired text color here
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
                anchors.fill: parent
            }
        onClicked: root.fadeOut()
    }

    Row {
        anchors.fill: parent
        anchors.margins: 12
        spacing: 12

        Text {
                id: msgText
                text: root.message
                wrapMode: Text.WordWrap
                color: "white"
                font.pixelSize: 16
                anchors.left: parent.left
                anchors.right: parent.right
                //anchors.margins: 12
                anchors.top: parent.top
                //anchors.topMargin: 12
                //anchors.rightMargin: 32  // Leave space for close button
            }
    }

    Timer {
        interval: duration
        running: true
        repeat: false
        onTriggered: root.fadeOut()
    }

    function fadeOut() {
        if (opacity > 0) {
            opacity = 0
            destroyTimer.start()
        }
    }

    Timer {
        id: destroyTimer
        interval: 300
        running: false
        onTriggered: root.destroy()
    }

    Component.onCompleted: root.opacity = 1
}
