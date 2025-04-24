import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import QtQuick.Window 2.15

Window {
    id: root
    visible: true
    width: 1024
    height: 768
    title: "Deye Monitor"
    color: "#f0f0f0"

    property string instance: "001" // Instance ID, can be changed programmatically

    // This property will hold the latest sensor data from the backend
    property var sensorData: ({})

    ScrollView {
        anchors.fill: parent
        contentWidth: parent.width
        ScrollBar.horizontal.policy: ScrollBar.AlwaysOff

        GridLayout {
            id: cardsLayout
            width: parent.width - 40
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.top: parent.top
            anchors.topMargin: 20

            columns: {
                if (root.width >= 1400) return 3;
                if (root.width >= 900) return 2;
                return 1;
            }

            columnSpacing: 20
            rowSpacing: 20

            // Battery Status Card
            Card {
                Layout.fillWidth: true
                title: "Battery Status"

                model: [
                    { label: "Battery SOC", sensor: "battery_soc", unit: "%" },
                    { label: "Battery Voltage", sensor: "battery_voltage", unit: "V" },
                    { label: "Battery Power", sensor: "battery_power", unit: "W" },
                    { label: "Battery Current", sensor: "battery_current", unit: "mA" },
                    { label: "Battery Temperature", sensor: "battery_temperature", unit: "°C" },
                    { label: "Daily Battery Charge", sensor: "daily_battery_charge", unit: "kWh" },
                    { label: "Daily Battery Discharge", sensor: "daily_battery_discharge", unit: "kWh" },
                    { label: "Total Battery Charge", sensor: "total_battery_charge", unit: "kWh" },
                    { label: "Total Battery Discharge", sensor: "total_battery_discharge", unit: "kWh" }
                ]
            }

            // Grid Status Card
            Card {
                Layout.fillWidth: true
                title: "Grid Status"

                model: [
                    { label: "Grid Voltage L1", sensor: "grid_voltage_l1", unit: "V" },
                    { label: "Grid Voltage L2", sensor: "grid_voltage_l2", unit: "V" },
                    { label: "Grid Voltage L3", sensor: "grid_voltage_l3", unit: "V" },
                    { label: "Current L1", sensor: "current_l1", unit: "A" },
                    { label: "Current L2", sensor: "current_l2", unit: "A" },
                    { label: "Current L3", sensor: "current_l3", unit: "A" },
                    { label: "Total Grid Power", sensor: "total_grid_power", unit: "W" },
                    { label: "GridSell Power", sensor: "gridsell_power", unit: "W" },
                    { label: "Daily Energy Bought", sensor: "daily_energy_bought", unit: "kWh" },
                    { label: "Daily Energy Sold", sensor: "daily_energy_sold", unit: "kWh" },
                    { label: "Total Energy Bought", sensor: "total_energy_bought", unit: "kWh" },
                    { label: "Total Energy Sold", sensor: "total_energy_sold", unit: "kWh" }
                ]
            }

            // Solar Production Card
            Card {
                Layout.fillWidth: true
                title: "Solar Production"

                model: [
                    { label: "PV1 Voltage", sensor: "pv1_voltage", unit: "V" },
                    { label: "PV1 Current", sensor: "pv1_current", unit: "A" },
                    { label: "PV1 Power", sensor: "pv1_power", unit: "W" },
                    { label: "PV2 Voltage", sensor: "pv2_voltage", unit: "V" },
                    { label: "PV2 Current", sensor: "pv2_current", unit: "A" },
                    { label: "PV2 Power", sensor: "pv2_power", unit: "W" },
                    { label: "Daily Production", sensor: "daily_production", unit: "kWh" },
                    { label: "Total Production", sensor: "total_production", unit: "kWh" }
                ]
            }

            // Load Consumption Card
            Card {
                Layout.fillWidth: true
                title: "Load Consumption"

                model: [
                    { label: "Load Voltage L1", sensor: "load_voltage_l1", unit: "V" },
                    { label: "Load Voltage L2", sensor: "load_voltage_l2", unit: "V" },
                    { label: "Load Voltage L3", sensor: "load_voltage_l3", unit: "V" },
                    { label: "Load L1 Power", sensor: "load_l1_power", unit: "W" },
                    { label: "Load L2 Power", sensor: "load_l2_power", unit: "W" },
                    { label: "Load L3 Power", sensor: "load_l3_power", unit: "W" },
                    { label: "Total Load Power", sensor: "total_load_power", unit: "W" },
                    { label: "Day Load Power", sensor: "day_load_power", unit: "W" },
                    { label: "Daily Load Consumption", sensor: "daily_load_consumption", unit: "kWh" },
                    { label: "Total Load Consumption", sensor: "total_load_consumption", unit: "kWh" }
                ]
            }

            // Inverter Status Card
            Card {
                Layout.fillWidth: true
                title: "Inverter Status"

                model: [
                    { label: "Inverter L1 Power", sensor: "inverter_l1_power", unit: "W" },
                    { label: "Inverter L2 Power", sensor: "inverter_l2_power", unit: "W" },
                    { label: "Inverter L3 Power", sensor: "inverter_l3_power", unit: "W" },
                    { label: "AC Temperature", sensor: "ac_temperature", unit: "°C" },
                    { label: "DC Temperature", sensor: "dc_temperature", unit: "°C" },
                    { label: "Total Active IN Power", sensor: "total_active_in_power", unit: "W" }
                ]
            }

            // CT Sensors Card
            Card {
                Layout.fillWidth: true
                title: "CT Sensors"

                model: [
                    { label: "External CT L1 Power", sensor: "external_ct_l1_power", unit: "W" },
                    { label: "External CT L2 Power", sensor: "external_ct_l2_power", unit: "W" },
                    { label: "External CT L3 Power", sensor: "external_ct_l3_power", unit: "W" },
                    { label: "Internal CT L1 Power", sensor: "internal_ct_l1_power", unit: "W" },
                    { label: "Internal CT L2 Power", sensor: "internal_ct_l2_power", unit: "W" },
                    { label: "Internal CT L3 Power", sensor: "internal_ct_l3_power", unit: "W" },
                    { label: "Gen Port Power", sensor: "gen_port_power", unit: "W" }
                ]
            }
        }
    }

    // Card Component for reusability
    component Card: Rectangle {
        property string title: "Card Title"
        property var model: []

        Layout.preferredHeight: cardColumn.height + 40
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
                text: title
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
                model: parent.parent.model

                delegate: RowLayout {
                    Layout.fillWidth: true
                    spacing: 10

                    Text {
                        text: modelData.label
                        font.pixelSize: 14
                        color: "#505050"
                        Layout.fillWidth: true
                    }

                    Text {
                        id: valueText
                        text: {
                            const sensorKey = "deye_" + root.instance + "_" + modelData.sensor;
                            const value = root.sensorData[sensorKey] !== undefined ?
                            root.sensorData[sensorKey] : "N/A";
                            return value + " " + modelData.unit;
                        }

                        // Update the text when sensorData changes
                        Connections {
                            target: root
                            function onSensorDataChanged() {
                                // Properly calculate the new value
                                const sensorKey = "deye_" + root.instance + "_" + modelData.sensor;
                                const value = root.sensorData[sensorKey] !== undefined ?
                                root.sensorData[sensorKey] : "N/A";
                                valueText.text = value + " " + modelData.unit;
                            }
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

    // Connection to C++ backend
    Connections {
        target: deyeDataHandler // Your backend object that sends JSON data

        // This function will be called when new data is available from C++
        function onDataUpdated(jsonData) {
            // Update the sensorData property with the new JSON data
            root.sensorData = jsonData;
        }
    }
}
