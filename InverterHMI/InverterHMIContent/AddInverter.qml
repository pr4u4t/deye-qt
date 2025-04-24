import QtQuick 6.8
import QtQuick.Controls 6.8
import QtQuick.Layouts 6.8
import QtQuick.Window 6.8

Page {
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
                    font: myCombo.font
                    padding: myCombo.padding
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
                    id: pathField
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
                    onClicked: addDialog.close()
                }

                Button {
                    text: "OK"
                    Layout.alignment: Qt.AlignRight
                    onClicked: {
                        let valid = true;

                        addDialog.nameError = addDialog.nameText.trim() === "";
                        addDialog.manufacturerError = addDialog.manufacturerText.trim() === "";
                        addDialog.modelError = addDialog.modelText.trim() === "";
                        addDialog.pathError = addDialog.pathText.trim() === "";

                        valid = !addDialog.nameError && !addDialog.manufacturerError &&
                                !addDialog.modelError && !addDialog.pathError;

                        if (valid) {
                            console.log("All fields OK — proceed")
                            const setts = {
                                instance: addDialog.nameText.trim(),
                                device: addDialog.pathText.trim(),
                                manufacturer: addDialog.manufacturerText.trim(),
                                model: addDialog.modelText.trim()
                            }
                            let inv = InverterRepository.create(setts, setts.manufacturer, setts.model);
                            inv.connectDevice();
                            inv.readReport();
                            if(inv === null){
                                console.log("Failed to create inverter instance");
                            } else {
                                addDialog.close()
                                root.inverters.push({
                                    name: inv.instance,
                                    model: inv.model,
                                    manufacturer: inv.manufacturer,
                                    path: inv.path
                                })
                                inverterList.model = root.inverters;
                            }
                        } else {
                            console.log("Some fields are empty");
                        }
                    }
                }
            }
        }
    }
