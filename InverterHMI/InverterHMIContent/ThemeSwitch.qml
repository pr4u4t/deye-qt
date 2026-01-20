import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material

Item {
    id: root
    width: 120
    height: 40

    property bool checked: false
    property color lightColor: "#FFD54F"
    property color darkColor: "#424242"
    property color lightHandleColor: "white"  // Dark handle for light background
    property color darkHandleColor: "#424242"     // White handle for dark background
    property color activeColor: Material.accent
    property real animationDuration: 200

    signal toggled()

    Rectangle {
        id: background
        anchors.fill: parent
        radius: height / 2
        color: checked ? darkColor : lightColor
        border.width: 2
        border.color: checked ? Material.accent : "#E0E0E0"

        Behavior on color {
            ColorAnimation { duration: animationDuration }
        }

        Behavior on border.color {
            ColorAnimation { duration: animationDuration }
        }

        // Light mode icon (sun)
        Text {
            id: sunIcon
            text: "☀️"
            font.pixelSize: 18
            anchors.left: parent.left
            anchors.leftMargin: 8
            anchors.verticalCenter: parent.verticalCenter
            opacity: checked ? 0.3 : 1.0

            Behavior on opacity {
                NumberAnimation { duration: animationDuration }
            }
        }

        // Dark mode icon (moon)
        Text {
            id: moonIcon
            text: "🌙"
            font.pixelSize: 16
            anchors.right: parent.right
            anchors.rightMargin: 8
            anchors.verticalCenter: parent.verticalCenter
            opacity: checked ? 1.0 : 0.3

            Behavior on opacity {
                NumberAnimation { duration: animationDuration }
            }
        }

        // Sliding handle
        Rectangle {
            id: handle
            width: parent.height - 8
            height: parent.height - 8
            radius: width / 2
            anchors.verticalCenter: parent.verticalCenter
            x: checked ? parent.width - width - 4 : 4
            color: checked ? darkHandleColor : lightHandleColor

            // Shadow effect
            Rectangle {
                anchors.centerIn: parent
                width: parent.width + 4
                height: parent.height + 4
                radius: width / 2
                color: "transparent"
                border.color: "#20000000"
                border.width: 1
                z: -1
            }

            Behavior on x {
                NumberAnimation {
                    duration: animationDuration
                    easing.type: Easing.OutCubic
                }
            }

            Behavior on color {
                ColorAnimation { duration: animationDuration }
            }
        }

        MouseArea {
            anchors.fill: parent
            onClicked: {
                root.checked = !root.checked
                root.toggled()
            }
        }
    }
}
