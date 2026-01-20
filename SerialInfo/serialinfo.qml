import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import QtQuick.Window 2.15
import QtQuick.Controls.Fusion

Window {
    id: root
    visible: true
    width: 800
    height: 600
    title: "Serial Port Information"
    color: "#f0f0f0"

    property var serialPortsModel: []

    onSerialPortsModelChanged: {
        refreshButton.spinning = false
    }

    Button {
        id: refreshButton
        width: 120
        height: 35
        text: ""
        property bool spinning: false

        anchors {
            top: parent.top
            right: parent.right
            margins: 10
        }

        font {
            pixelSize: 14
            bold: true
        }

        background: Rectangle {
            color: refreshButton.hovered ? "#1976D2" : "#2196F3"
            radius: 5
            border.color: "#1565C0"
            border.width: 1
        }

        contentItem: Item {
            anchors.fill: parent

            Image {
                id: refreshIcon
                width: 16
                height: 16
                anchors.verticalCenter: parent.verticalCenter
                anchors.horizontalCenter: parent.horizontalCenter
                anchors.horizontalCenterOffset: -(refreshText.implicitWidth + 6) / 2
                source: "qrc:/icons/refresh.svg"
                rotation: 0
                transformOrigin: Item.Center
                NumberAnimation on rotation {
                    id: rotationAnim
                    from: 360
                    to: 0
                    duration: 1000
                    loops: Animation.Infinite
                    running: refreshButton.spinning
                }
            }

            Text {
                id: refreshText
                text: "Refresh"
                font: refreshButton.font
                color: "white"
                anchors.verticalCenter: parent.verticalCenter
                anchors.left: refreshIcon.right
                anchors.leftMargin: 6
            }
        }

        onClicked: {
            refreshButton.spinning = true
            root.refreshRequested()
        }
    }


    Text {
        id: headerText
        text: "Available Serial Ports"
        font.pixelSize: 24
        font.bold: true
        anchors {
            top: parent.top
            left: parent.left
            margins: 20
        }
    }

    ScrollView {
        id: scrollView
        anchors {
            top: headerText.bottom
            left: parent.left
            right: parent.right
            bottom: parent.bottom
            margins: 10
        }
        clip: true

        GridView {
            id: gridView
            width: parent.width
            height: parent.height
            cellWidth: 380
            cellHeight: 240
            model: serialPortsModel

            delegate: Rectangle {
                width: 360
                height: 220
                color: "#ffffff"
                radius: 10
                border.color: "#dddddd"
                border.width: 1

                MouseArea {
                    anchors.fill: parent
                    hoverEnabled: true
                    onEntered: parent.color = "#f5f5f5"
                    onExited: parent.color = "#ffffff"
                }

                ColumnLayout {
                    anchors {
                        fill: parent
                        margins: 10
                    }
                    spacing: 5

                    // Port Name Header
                    Rectangle {
                        Layout.fillWidth: true
                        height: 35
                        color: "#2196F3"
                        radius: 5

                        Label {
                            anchors.centerIn: parent
                            text: modelData.portName || "Unknown Port"
                            font.pixelSize: 14
                            font.bold: true
                            color: "white"
                        }
                    }

                    // Port Details
                    GridLayout {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        columns: 2
                        rowSpacing: 3
                        columnSpacing: 8

                        // Location
                        Label {
                            text: "Location:"
                            font.bold: true
                            font.pixelSize: 12
                            color: "#000"
                        }
                        Label {
                            text: modelData.systemLocation || "N/A"
                            Layout.fillWidth: true
                            elide: Text.ElideRight
                            font.pixelSize: 12
                            color: "#000"
                        }

                        // Description
                        Label {
                            text: "Description:"
                            font.bold: true
                            font.pixelSize: 12
                            color: "#000"
                        }
                        Label {
                            text: modelData.description || "N/A"
                            Layout.fillWidth: true
                            elide: Text.ElideRight
                            font.pixelSize: 12
                            color: "#000"
                        }

                        // Manufacturer
                        Label {
                            text: "Manufacturer:"
                            font.bold: true
                            font.pixelSize: 12
                            color: "#000"
                        }
                        Label {
                            text: modelData.manufacturer || "N/A"
                            Layout.fillWidth: true
                            elide: Text.ElideRight
                            font.pixelSize: 12
                            color: "#000"
                        }

                        // Serial Number
                        Label {
                            text: "Serial Number:"
                            font.bold: true
                            font.pixelSize: 12
                            color: "#000"
                        }
                        Label {
                            text: modelData.serialNumber || "N/A"
                            Layout.fillWidth: true
                            elide: Text.ElideRight
                            font.pixelSize: 12
                            color: "#000"
                        }

                        // Vendor ID
                        Label {
                            text: "Vendor ID:"
                            font.bold: true
                            font.pixelSize: 12
                            color: "#000"
                        }
                        Label {
                            text: modelData.vendorIdentifier ? "0x" + modelData.vendorIdentifier.toString(16).toUpperCase() : "N/A"
                            Layout.fillWidth: true
                            font.pixelSize: 12
                            color: "#000"
                        }

                        // Product ID
                        Label {
                            text: "Product ID:"
                            font.bold: true
                            font.pixelSize: 12
                            color: "#000"
                        }
                        Label {
                            text: modelData.productIdentifier ? "0x" + modelData.productIdentifier.toString(16).toUpperCase() : "N/A"
                            Layout.fillWidth: true
                            font.pixelSize: 12
                            color: "#000"
                        }

                        // Status
                        Label {
                            text: "Status:"
                            font.bold: true
                            font.pixelSize: 12
                            color: "#000"
                        }
                        Label {
                            text: modelData.isBusy ? "Busy" : "Available"
                            color: modelData.isBusy ? "red" : "green"
                            font.bold: true
                            font.pixelSize: 12
                        }
                    }
                }
            }
        }
    }

    signal refreshRequested()
}
