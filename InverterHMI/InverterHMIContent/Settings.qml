import QtQuick 6.8
import QtQuick.Controls 6.8
import QtQuick.Layouts 6.8

Page {
    id: root
    property var inverters: []
    signal requestPush(string elem)

    Component.onCompleted: {
        console.log("Settings::onCompleted");
        const list = InverterRepository.inverters();
        for (let i = 0; i < list.length; ++i) {
            const inverter = list[i];
            inverters.push({
                name: inverter.instance,
                manufacturer: inverter.manufacturer,
                model: inverter.model,
                path: inverter.path
            });
        }
        console.log("Inverter model initialized:", inverters.length, inverters);
        inverterList.model = root.inverters
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 20
        spacing: 15

        Label {
            text: "Inverter Settings"
            font.pointSize: 20
            font.bold: true
        }

        ListView {
            id: inverterList
            Layout.fillWidth: true
            Layout.fillHeight: true
            model: root.inverters

            delegate: Rectangle {
                height: 60
                width: parent.width
                color: "#f5f5f5"
                border.color: "#ccc"
                radius: 6

                RowLayout {
                    anchors.fill: parent
                    anchors.margins: 10
                    spacing: 10

                    Label {
                        text: "Name: " + modelData.name
                        anchors.verticalCenter: parent.verticalCenter
                    }
                    Label {
                        text: "Manufacturer: " + modelData.manufacturer
                        anchors.verticalCenter: parent.verticalCenter
                    }
                    Label {
                        text: "Model: " + modelData.model
                        anchors.verticalCenter: parent.verticalCenter
                    }
                    Label {
                        text: "Path: " + modelData.path
                        anchors.verticalCenter: parent.verticalCenter
                    }

                    Button {
                        text: "Remove"
                        anchors.verticalCenter: parent.verticalCenter

                        onClicked: {
                            const tmp = inverters[index];
                            root.inverters.splice(index, 1);
                            inverterList.model = root.inverters; // refresh
                            InverterRepository.remove(tmp.name);
                        }
                    }
                }
            }
        }


        Button {
            text: "Add Inverter"
            Layout.alignment: Qt.AlignHCenter
            onClicked: {
                console.log("Settings::addInverter");
                root.requestPush("AddInverter.qml");
            }
        }
    }
}
