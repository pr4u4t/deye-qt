import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import Inverter 1.0

ViewPage {
    property var inverters: []
    id: invs
    property int currentTab: 0

    function invertersInit(){
        console.log("Inverters::invertersInit");
        const names = InverterRepository.names();
        inverters = names.map(name => ({ instance: name }));
        console.log("Initialized inverters:", JSON.stringify(inverters));
    }

    function inverterCreated(name){
        console.log("Inverters::inverterCreated")
        if(inverters === undefined){
            console.log("inverters property not defined");
        }
        inverters.push({name: name});
        console.log("Inverter registered: "+name);
    }

    function inverterRemoved(name){
        console.log("Inverters::inverterRemoved")
        console.log("Inverter removed: "+name);
    }

    Component.onCompleted: {
        console.log("Inverters::onCompleted")

        if(InverterRepository.isInitialized() !== true){
            console.log("Repository is not yet initialized");
            InverterRepository.initialized.connect(invs.invertersInit);
        } else {
            invertersInit();
        }

        InverterRepository.inverterCreated.connect(invs.inverterCreated);
        InverterRepository.inverterRemoved.connect(invs.inverterRemoved);
    }

    ColumnLayout {
        anchors.fill: parent

        // If inverters list is empty, show a message and button
        Item {
            visible: invs.inverters.length === 0
            anchors.fill: parent
            ColumnLayout {
                width: parent.width/2
                anchors.centerIn: parent

                Text {
                    text: "No inverters found. Please add an inverter."
                    font.pixelSize: 18
                    color: "gray"
                    anchors.horizontalCenter: parent.horizontalCenter
                }

                Button {
                    text: "Add Inverter"
                    anchors.horizontalCenter: parent.horizontalCenter
                    onClicked: {
                        console.log("Add inverter clicked");
                        // Add logic to open the Add Inverter dialog or perform any other action
                        invs.requestPush("Settings.qml");
                    }
                }
            }
        }

        // TabBar to select different inverters
        TabBar {
            id: tabBar
            Layout.fillWidth: true
            currentIndex: invs.currentTab
            onCurrentIndexChanged: invs.currentTab = currentIndex

            Repeater {
                model: invs.inverters

                delegate: TabButton {
                    required property var modelData
                    text: "Inverter " + modelData.instance
                }
            }
        }

        // StackLayout to show the selected inverter details
        StackLayout {
            id: inverterStack
            Layout.fillWidth: true
            Layout.fillHeight: true
            currentIndex: invs.currentTab

            Repeater {
                model: invs.inverters

                delegate: Inverter {
                    required property var modelData
                    instance: modelData.instance
                    sensorData: modelData.sensorData
                }
            }
        }
    }
}

