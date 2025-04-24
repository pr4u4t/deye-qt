import QtQuick 6.8
import QtQuick.Layouts 6.8
import QtQuick.Controls 6.8

Rectangle {
    property string title: "Card Title"
    property var model: []
    id: card

    // Automatically adjust height based on content
    height: cardColumn.height + 40
    radius: 6
    color: "white"
    border.color: "#e0e0e0"
    border.width: 1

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
            text: card.title
            font.pixelSize: 20
            font.bold: true
            color: "#303030"
            Layout.fillWidth: true
        }

        Rectangle {
            Layout.fillWidth: true
            height: 1
            color: "#e0e0e0"
        }

        Repeater {
            model: card.model

            delegate: RowLayout {
                required property var modelData
                Layout.fillWidth: true
                spacing: 10

                Text {
                    text: parent.modelData.label
                    font.pixelSize: 14
                    color: "#505050"
                    Layout.fillWidth: true
                }

                Text {
                    id: valueText
                    text: {
                        const value = (parent.modelData.value === undefined) ? "N/A" : parent.modelData.value;
                        return value + " " + parent.modelData.unit;
                    }
                    font.pixelSize: 14
                    font.bold: true
                    color: "#303030"
                    horizontalAlignment: Text.AlignRight
                }
            }
        }
    }
}
