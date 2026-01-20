import QtQuick 6.8
import QtQuick.Controls 6.8
import QtQuick.Controls.Material 6.8
import QtQuick.Layouts 6.8
import Inverter 1.0

pragma ComponentBehavior: Bound

ViewPage {
    id: root
    property var inverters: []
    property int inverterCount: inverters.length

    function inverterCreated(name, inv){
        console.log(`Settings::inverterCreated ${name}`);
        inverters.push({
            name: inv.instance,
            manufacturer: inv.manufacturer,
            model: inv.model,
            path: inv.path
        });

        inverterList.model = root.inverters
        root.inverterCount = root.inverters.length // Update count
    }

    function inverterRemoved(inv){
        let index = inverters.findIndex(item => item.name === inv.name);

        if (index !== -1) {
            console.log(`removed inverter at ${index}`);
            inverters.splice(index, 1);  // remove 1 item at 'index'
            root.inverterCount = root.inverters.length // Update count
        }
    }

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
        root.inverterCount = root.inverters.length // Update count
        InverterRepository.inverterCreated.connect(inverterCreated);
        InverterRepository.inverterRemoved.connect(inverterRemoved);
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 20
        spacing: 15

        Label {
            text: "Inverter Settings"
            font.pointSize: 20
            font.bold: true
            color: Material.foreground
            Material.theme: root.Material.theme
        }

        ListView {
            id: inverterList
            Layout.fillWidth: true
            Layout.fillHeight: true
            model: root.inverters

            delegate: Pane {
                width: ListView.view.width
                height: 80
                id: invDelegate

                required property var modelData
                required property int index

                Material.elevation: 2
                Material.theme: root.Material.theme

                // Add some spacing between cards
                topPadding: 8
                bottomPadding: 8
                leftPadding: 16
                rightPadding: 16

                RowLayout {
                    anchors.fill: parent
                    spacing: 16

                    // Combine labels in one column for a cleaner layout
                    ColumnLayout {
                        spacing: 4
                        Layout.alignment: Qt.AlignVCenter

                        Label {
                            text: invDelegate.modelData.name
                            font.bold: true
                            font.pointSize: 14
                            color: Material.foreground
                            Material.theme: root.Material.theme
                        }
                        Label {
                            text: invDelegate.modelData.manufacturer
                            font.pointSize: 12
                            color: Material.hintTextColor
                            Material.theme: root.Material.theme
                        }
                    }

                    ColumnLayout {
                        spacing: 4
                        Layout.alignment: Qt.AlignVCenter

                        Label {
                            text: "Model"
                            font.pointSize: 10
                            color: Material.hintTextColor
                            Material.theme: root.Material.theme
                        }
                        Label {
                            text: invDelegate.modelData.model
                            color: Material.foreground
                            Material.theme: root.Material.theme
                        }
                    }

                    ColumnLayout {
                        spacing: 4
                        Layout.fillWidth: true
                        Layout.alignment: Qt.AlignVCenter

                        Label {
                            text: "Path"
                            font.pointSize: 10
                            color: Material.hintTextColor
                            Material.theme: root.Material.theme
                        }
                        Label {
                            text: invDelegate.modelData.path
                            color: Material.hintTextColor
                            font.italic: true
                            Layout.fillWidth: true
                            elide: Text.ElideRight
                            Material.theme: root.Material.theme
                        }
                    }

                    Button {
                        text: "Remove"
                        Layout.alignment: Qt.AlignVCenter
                        icon.source: "qrc:/icons/delete.svg"
                        icon.width: 18
                        icon.height: 18

                        Material.background: Material.Red
                        Material.foreground: "white"
                        Material.theme: root.Material.theme
                        Material.elevation: 1

                        onClicked: {
                            const tmp = root.inverters[invDelegate.index];
                            root.inverters.splice(invDelegate.index, 1);
                            inverterList.model = root.inverters;
                            root.inverterCount = root.inverters.length; // Update count
                            InverterRepository.remove(tmp.name);
                        }
                    }
                }
            }
        }

        // Empty state when no inverters
        Label {
            visible: root.inverterCount === 0
            text: "No inverters configured"
            color: Material.hintTextColor
            font.italic: true
            Layout.alignment: Qt.AlignHCenter
            Layout.topMargin: 40
            Material.theme: root.Material.theme
        }

        Button {
            text: "Add Inverter"
            Layout.alignment: Qt.AlignHCenter
            Layout.topMargin: 20

            Material.background: Material.accent
            Material.foreground: Material.primaryTextColor
            Material.theme: root.Material.theme
            Material.elevation: 2

            icon.source: "qrc:/icons/add.svg"
            icon.width: 16
            icon.height: 16

            onClicked: {
                console.log("Settings::addInverter");
                root.requestPush("AddInverter.qml");
            }
        }
    }
}
