import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import QtQuick.Layouts

Item {
    id: root
    property date currentTime: new Date()

    // Remove isDarkTheme and use Material theme properties
    Material.theme: Material.System // Inherits from parent by default

    RowLayout {
        anchors.fill: parent
        anchors.margins: 5
        spacing: 10

        Label {
            id: dateText
            color: Material.foreground
            font.pixelSize: 18
            Layout.alignment: Qt.AlignVCenter
            elide: Text.ElideRight
            text: Qt.formatDateTime(root.currentTime, "dddd, MMMM d, yyyy")
            Material.theme: root.Material.theme

            // Smooth color transition when theme changes
            Behavior on color {
                ColorAnimation { duration: 200 }
            }
        }

        Label {
            id: timeText
            color: Material.foreground
            font.pixelSize: 24
            font.bold: true
            Layout.alignment: Qt.AlignVCenter
            elide: Text.ElideRight
            text: Qt.formatDateTime(root.currentTime, "HH:mm:ss")
            Material.theme: root.Material.theme

            // Smooth color transition when theme changes
            Behavior on color {
                ColorAnimation { duration: 200 }
            }
        }
    }

    Timer {
        interval: 1000
        running: true
        repeat: true
        id: timer
        onTriggered: {
            root.currentTime = new Date()
        }
    }
}
