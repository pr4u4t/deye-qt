import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Window {
    visible: true
    width: 600
    height: 400
    title: qsTr("Discovered Services")

    function formatTimestamp(ms, format = "yyyy-MM-dd hh:mm:ss") {
        return Qt.formatDateTime(new Date(ms), format);
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 10

        Label {
            text: "Discovered Services"
            font.pixelSize: 20
            Layout.alignment: Qt.AlignHCenter
        }

        // Header Row
        Rectangle {
            color: "#cccccc"
            height: 30
            Layout.fillWidth: true

            RowLayout {
                anchors.fill: parent
                anchors.margins: 8
                spacing: 10

                Text {
                    text: "Name"
                    font.bold: true
                    Layout.fillWidth: true
                }

                Text {
                    text: "Last Seen"
                    font.bold: true
                    Layout.fillWidth: true
                }

                Text {
                    text: "Host:Port"
                    font.bold: true
                    width: 150
                }

                Text {
                    text: "Version"
                    font.bold: true
                    width: 80
                }
            }
        }

        // Data ListView
        ListView {
            id: listView
            Layout.fillWidth: true
            Layout.fillHeight: true
            model: serviceModel

            delegate: Rectangle {
                width: listView.width
                height: 50
                color: index % 2 === 0 ? "#eeeeee" : "#ffffff"

                RowLayout {
                    anchors.fill: parent
                    anchors.margins: 8
                    spacing: 10

                    Text {
                        text: name
                        Layout.fillWidth: true
                        elide: Text.ElideRight
                    }

                    Text {
                        text: formatTimestamp(lastSeen * 1000)
                        Layout.fillWidth: true
                        elide: Text.ElideRight
                    }

                    Text {
                        text: host + ":" + port
                        font.pixelSize: 12
                        color: "#666"
                        width: 150
                    }

                    Text {
                        text: version
                        font.pixelSize: 12
                        color: "#999"
                        width: 80
                    }
                }
            }
        }
    }
}
