import QtQuick 6.8
import QtQuick.Controls 6.8
import QtQuick.Layouts 6.8
import QtQuick.Window 6.8
import Inverter 1.0

ViewPage {
    id: addInverter
    title: "Add New Inverter"

    property string nameText: ""
    property string manufacturerText: ""
    property string modelText: ""
    property string pathText: ""

    property bool nameError: false
    property bool manufacturerError: false
    property bool modelError: false
    property bool pathError: false

    FocusScope {
        id: rootFocusScope
        anchors.fill: parent

        // Background TapHandler to catch taps
        TapHandler {
            id: backgroundTapHandler
            //anchors.fill: parent
            onTapped: {
                console.log("tapped!")
                //textField.focus = false // Clear focus from TextField
                rootFocusScope.focus = true // Optional: Give focus to root
            }
        }


        ColumnLayout {
            spacing: 10
            width: parent.width

            GridLayout {
                id: formLayout
                columns: 2
                columnSpacing: 10
                rowSpacing: 10

                // Instance Name field
                Label {
                    text: "Instance Name:"
                    Layout.alignment: Qt.AlignRight | Qt.AlignVCenter
                }
                TextField {
                    id: nameField
                    placeholderText: "Instance Name"
                    font: manufacturerComboBox.font
                    padding: manufacturerComboBox.padding
                    Layout.fillWidth: true
                }

                // Manufacturer field
                Label {
                    text: "Manufacturer:"
                    Layout.alignment: Qt.AlignRight | Qt.AlignVCenter
                }
                ComboBox {
                    id: manufacturerComboBox
                    model: InverterRepository.manufacturers()
                    Layout.fillWidth: true

                    Component.onCompleted: {
                        currentIndex = 0  // Select first item
                        modelComboBox.model = InverterRepository.models(model[currentIndex])
                    }

                    onCurrentIndexChanged: {
                        // Get the new selected manufacturer directly from the model
                        var selectedManufacturer = model[currentIndex]
                        console.log("Selected manufacturer:", selectedManufacturer)
                        modelComboBox.model = InverterRepository.models(selectedManufacturer)
                        // Additional logic based on selection
                    }
                }

                Label {
                    text: "Model:"
                    Layout.alignment: Qt.AlignRight | Qt.AlignVCenter
                }
                ComboBox {
                    id: modelComboBox
                    //model: InverterRepository.manufacturers()
                    Layout.fillWidth: true

                    Component.onCompleted: {
                        currentIndex = 0  // Select first item
                    }

                    onCurrentIndexChanged: {
                        console.log("Selected manufacturer:", currentText)
                        // Additional logic based on selection
                    }
                }

                // Path field
                Label {
                    text: "Path:"
                    Layout.alignment: Qt.AlignRight | Qt.AlignVCenter
                }
                ComboBox {
                    id: pathComboBox
                    editable: true
                    model: SerialPortManager.portNames()
                    Layout.fillWidth: true

                    Component.onCompleted: {
                        currentIndex = 0  // Select first item
                    }

                    onCurrentIndexChanged: {
                        //console.log("Selected manufacturer:", currentText)
                        // Additional logic based on selection
                    }
                }
            }

            RowLayout {
                Layout.alignment: Qt.AlignRight
                spacing: 10

                Button {
                    text: "Cancel"
                    onClicked: {
                        console.log("close clicked");
                        addInverter.requestPop("AddInverter.qml");
                    }
                }

                Button {
                    text: "OK"
                    Layout.alignment: Qt.AlignRight
                    onClicked: {
                        let valid = true;

                        addInverter.nameError = nameField.text.trim() === "";
                        addInverter.manufacturerError = manufacturerComboBox.currentText.trim() === "";
                        addInverter.modelError = modelComboBox.currentText.trim() === "";
                        addInverter.pathError = pathComboBox.currentText.trim() === "";

                        console.log(`name error: ${addInverter.nameError}`);
                        console.log(`manufacturer error: ${addInverter.manufacturerError}`);
                        console.log(`model error: ${addInverter.modelError}`);
                        console.log(`path error: ${addInverter.pathError}`);

                        valid = !addInverter.nameError && !addInverter.manufacturerError &&
                                !addInverter.modelError && !addInverter.pathError;

                        console.log(`valid: ${valid}`);

                        if (valid) {
                            console.log("All fields OK — proceed")
                            const setts = {
                                instance: nameField.text.trim(),
                                device: pathComboBox.currentText.trim(),
                                manufacturer: manufacturerComboBox.currentText.trim(),
                                model: modelComboBox.currentText.trim()
                            }
                            let inv = InverterRepository.create(setts, setts.manufacturer, setts.model);
                            if(inv === null){
                                console.log("Failed to create inverter instance");
                                addInverter.notify("warning", "Failed to create inverter instance");
                            } else {
                                addInverter.notify(null, "Created inverter");
                                /*
                                root.inverters.push({
                                    name: inv.instance,
                                    model: inv.model,
                                    manufacturer: inv.manufacturer,
                                    path: inv.path
                                });
                                inverterList.model = root.inverters;
                                */

                                if(inv.connectDevice() !== true){
                                    console.log("Failed to connect inverter");
                                    addInverter.notify("warning", "Failed to connect inverter");
                                } else {
                                    addInverter.notify(null, "Connected to inverter");
                                }

                                if(inv.isConnected()){
                                    inv.readReport();
                                }

                                addInverter.requestPop("AddInverter.qml");
                            }
                        } else {
                            console.log("Some fields are empty or invalid");
                            addInverter.notify("warning", "Some fields are empty or invalid");
                        }
                    }
                }
            }
        }
    }
}
