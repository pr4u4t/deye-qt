import QtQuick
import QtQuick.Layouts
import QtQuick.Controls
import QtQuick.Controls.Material

Rectangle {
    id: card
    property string title: "Card Title"
    property var model: []

    radius: 6

    // Theme-aware colors
    readonly property bool dark: Material.theme === Material.Dark
    color: dark ? Material.color(Material.Grey, Material.Shade900) : Material.color(Material.Grey, Material.Shade50)
    border.color: dark ? Material.color(Material.Grey, Material.Shade700) : Material.color(Material.Grey, Material.Shade300)
    border.width: 1

    Rectangle {
        anchors.fill: parent
        anchors.topMargin: 2
        anchors.leftMargin: 1
        anchors.rightMargin: -1
        anchors.bottomMargin: -2
        radius: parent.radius
        color: dark ? "#30000000" : "#15000000"
        z: -1

        Behavior on color {
            ColorAnimation { duration: 200 }
        }
    }

    Behavior on color {
        ColorAnimation { duration: 200 }
    }

    Behavior on border.color {
        ColorAnimation { duration: 200 }
    }

    height: cardColumn.height + 40

    onModelChanged: Qt.callLater(updateCardHeight)

    function updateCardHeight() {
        card.height = titleText.height + 1 + contentListView.contentHeight + 60;
    }

    ColumnLayout {
        id: cardColumn
        anchors {
            top: parent.top
            left: parent.left
            right: parent.right
            margins: 20
        }
        spacing: 10

        Text {
            id: titleText
            text: card.title
            font.pixelSize: 20
            font.bold: true
            color: dark ? Material.color(Material.Grey, Material.Shade100) : Material.color(Material.Grey, Material.Shade800)
            Layout.fillWidth: true

            Behavior on color {
                ColorAnimation { duration: 200 }
            }
        }

        Rectangle {
            Layout.fillWidth: true
            height: 1
            color: dark ? Material.color(Material.Grey, Material.Shade700) : Material.color(Material.Grey, Material.Shade300)

            Behavior on color {
                ColorAnimation { duration: 200 }
            }
        }

        ListView {
            id: contentListView
            Layout.fillWidth: true
            Layout.preferredHeight: contentHeight
            interactive: false
            spacing: 10
            model: card.model

            delegate: RowLayout {
                required property var modelData
                width: contentListView.width
                spacing: 10

                Text {
                    text: modelData.label
                    font.pixelSize: 14
                    color: dark ? Material.color(Material.Grey, Material.Shade300) : Material.color(Material.Grey, Material.Shade600)
                    Layout.fillWidth: true

                    Behavior on color {
                        ColorAnimation { duration: 200 }
                    }
                }

                Text {
                    text: {
                        const value = (modelData.value === undefined) ? "N/A" : modelData.value;
                        return value + " " + modelData.unit;
                    }
                    font.pixelSize: 14
                    font.bold: true
                    color: dark ? Material.color(Material.Grey, Material.Shade100) : Material.color(Material.Grey, Material.Shade800)
                    horizontalAlignment: Text.AlignRight

                    Behavior on color {
                        ColorAnimation { duration: 200 }
                    }
                }
            }

            onCountChanged: Qt.callLater(card.updateCardHeight)
            onContentHeightChanged: Qt.callLater(card.updateCardHeight)
        }
    }

    Component.onCompleted: Qt.callLater(updateCardHeight)
}
