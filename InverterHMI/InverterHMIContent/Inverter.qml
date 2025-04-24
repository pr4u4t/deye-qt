import QtQuick 6.8
import QtQuick.Controls 6.8
import QtQuick.Layouts 6.8
import QtQuick.Window 6.8
import InverterHMI 1.0

Page {
    id: inverter
    title: "Deye Monitor"
    width: Constants.width
    height: Constants.height
    property string instance: "001" // Instance ID, can be changed programmatically

    // This property will hold the latest sensor data from the backend
    property var sensorData: ({})

    function updateModels(){
        updateModel(battery.model);
        battery.model = battery.model;
        updateModel(grid.model);
        grid.model = grid.model;
        updateModel(solar.model);
        solar.model = solar.model;
        updateModel(load.model);
        load.model = load.model;
        updateModel(invstatus.model);
        invstatus.model = invstatus.model;
        updateModel(ct.model);
        ct.model = ct.model;
    }

    function reportReady(report){
        console.log("Inverter::reportReady");
        sensorData = report;
        console.log(JSON.stringify(sensorData, null, 2));
        updateModels();
    }

    function updateModel(model){
        console.log("Inverter::updateModel");
        console.log(JSON.stringify(model, null, 2));
        console.log("model row count: "+model.length);
        for (var i = 0; i < model.length; i++) {
            const key = instance+"_"+model[i].sensor;
            const val = sensorData[key];

            console.log(`k:${key} v:${val} t:${typeof sensorData[key]}`);

            switch(typeof sensorData[key]){
            case "string":
                model[i].value = "err!";
                break;
            case "number":
                model[i].value = val.toFixed(2);
                break;
            default:
                console.log("type cannot be handled: "+typeof sensorData[key]);
            }
        }
        console.log("model updated!");
        console.log(JSON.stringify(model, null, 2));
    }

    Component.onCompleted: {
        console.log("Inverter::onCompleted");
        let inv = InverterRepository.find(inverter.instance);
        console.log(inv);
        repeatingTimer.running = true;
        if(inv.isConnected() == false){
            inv.connectDevice();
        }

        inv.reportReady.connect(reportReady);
        inv.readReport();
        if(sensorData.keys() > 0){
            updateModels();
        }else if(inv.report().keys() > 0){
            sensorData = inv.report();
            updateModels();
        }
    }

    Timer {
        id: repeatingTimer
        interval: 5000
        repeat: true
        running: false // starts automatically
        onTriggered: {
            console.log("Inverter::Timer::onTriggered");
            let inv = InverterRepository.find(inverter.instance);
            if(inv === null){
                console.log("Failed to find inverter: "+inverter.instance);
                return;
            }
            inv.readReport();
        }
    }

    ScrollView {
        anchors.fill: parent
        contentWidth: parent.width
        ScrollBar.horizontal.policy: ScrollBar.AlwaysOff

        // Make sure we can scroll to the bottom space
        contentHeight: contentColumn.height

        Column {
            id: contentColumn
            width: parent.width
            height: cardsLayout.height+60

            GridLayout {
                id: cardsLayout
                width: parent.width - 40
                anchors.horizontalCenter: parent.horizontalCenter
                //anchors.top: parent.top
                anchors.topMargin: 20

                columns: {
                    if (inverter.width >= 1400) return 3;
                    if (inverter.width >= 900) return 2;
                    return 1;
                }

                columnSpacing: 20
                rowSpacing: 20

                // Battery Status Card
                InverterCard {
                    id: battery
                    Layout.fillWidth: true
                    title: "Battery Status"

                    model: [
                        { label: "Battery SOC", sensor: "battery_capacity_004", unit: "%" },
                        { label: "Battery Voltage", sensor: "battery_voltage_008", unit: "V" },
                        { label: "Battery Power", sensor: "battery_power_007", unit: "W" },
                        { label: "Battery Current", sensor: "battery_current_006", unit: "mA" },
                        { label: "Battery Temperature", sensor: "battery_temp_002", unit: "°C" },
                        { label: "Daily Battery Charge", sensor: "daily_battery_charge_042", unit: "kWh" },
                        { label: "Daily Battery Discharge", sensor: "daily_battery_discharge_043", unit: "kWh" },
                        { label: "Total Battery Charge", sensor: "total_battery_charge_048", unit: "kWh" },
                        { label: "Total Battery Discharge", sensor: "total_battery_discharge_050", unit: "kWh" }
                    ]
                }

                // Grid Status Card
                InverterCard {
                    id: grid
                    Layout.fillWidth: true
                    title: "Grid Status"

                    model: [
                        { label: "Grid Voltage L1", sensor: "grid_voltage_l1_012", unit: "V" },
                        { label: "Grid Voltage L2", sensor: "grid_voltage_l2_013", unit: "V" },
                        { label: "Grid Voltage L3", sensor: "grid_voltage_l3_014", unit: "V" },
                        { label: "Current L1", sensor: "current_l1_009", unit: "A" },
                        { label: "Current L2", sensor: "current_l2_010", unit: "A" },
                        { label: "Current L3", sensor: "current_l3_011", unit: "A" },
                        { label: "Total Grid Power", sensor: "total_grid_power_039", unit: "W" },
                        { label: "GridSell Power", sensor: "gridsell_power_029", unit: "W" },
                        { label: "Daily Energy Bought", sensor: "daily_energy_bought_044", unit: "kWh" },
                        { label: "Daily Energy Sold", sensor: "daily_energy_sold_045", unit: "kWh" },
                        { label: "Total Energy Bought", sensor: "total_energy_bought_052", unit: "kWh" },
                        { label: "Total Energy Sold", sensor: "total_energy_sold_054", unit: "kWh" }
                    ]
                }

                // Solar Production Card
                InverterCard {
                    id: solar
                    Layout.fillWidth: true
                    title: "Solar Production"

                    model: [
                        { label: "PV1 Voltage", sensor: "pv1_voltage_018", unit: "V" },
                        { label: "PV1 Current", sensor: "pv1_current_020", unit: "A" },
                        { label: "PV1 Power", sensor: "pv1_power_022", unit: "W" },
                        { label: "PV2 Voltage", sensor: "pv2_voltage_019", unit: "V" },
                        { label: "PV2 Current", sensor: "pv2_current_021", unit: "A" },
                        { label: "PV2 Power", sensor: "pv2_power_023", unit: "W" },
                        { label: "Daily Production", sensor: "daily_production_047", unit: "kWh" },
                        { label: "Total Production", sensor: "total_production_057", unit: "kWh" }
                    ]
                }

                // Load Consumption Card
                InverterCard {
                    id: load
                    Layout.fillWidth: true
                    title: "Load Consumption"

                    model: [
                        { label: "Load Voltage L1", sensor: "load_voltage_l1_015", unit: "V" },
                        { label: "Load Voltage L2", sensor: "load_voltage_l2_016", unit: "V" },
                        { label: "Load Voltage L3", sensor: "load_voltage_l3_017", unit: "V" },
                        { label: "Load L1 Power", sensor: "load_l1_power_036", unit: "W" },
                        { label: "Load L2 Power", sensor: "load_l2_power_037", unit: "W" },
                        { label: "Load L3 Power", sensor: "load_l3_power_038", unit: "W" },
                        { label: "Total Load Power", sensor: "total_load_power_040", unit: "W" },
                        { label: "Day Load Power", sensor: "day_load_power_024", unit: "W" },
                        { label: "Daily Load Consumption", sensor: "daily_load_consumption_046", unit: "kWh" },
                        { label: "Total Load Consumption", sensor: "total_load_consumption_055", unit: "kWh" }
                    ]
                }

                // Inverter Status Card
                InverterCard {
                    id: invstatus
                    Layout.fillWidth: true
                    title: "Inverter Status"

                    model: [
                        { label: "Inverter L1 Power", sensor: "inverter_l1_power_033", unit: "W" },
                        { label: "Inverter L2 Power", sensor: "inverter_l2_power_034", unit: "W" },
                        { label: "Inverter L3 Power", sensor: "inverter_l3_power_035", unit: "W" },
                        { label: "AC Temperature", sensor: "ac_temp_001", unit: "°C" },
                        { label: "DC Temperature", sensor: "dc_temp_003", unit: "°C" },
                        { label: "Total Active IN Power", sensor: "total_active_in_power_041", unit: "W" }
                    ]
                }

                // CT Sensors Card
                InverterCard {
                    id: ct
                    Layout.fillWidth: true
                    title: "CT Sensors"

                    model: [
                        { label: "External CT L1 Power", sensor: "external_ct_l1_power_025", unit: "W" },
                        { label: "External CT L2 Power", sensor: "external_ct_l2_power_026", unit: "W" },
                        { label: "External CT L3 Power", sensor: "external_ct_l3_power_027", unit: "W" },
                        { label: "Internal CT L1 Power", sensor: "internal_ct_l1_power_030", unit: "W" },
                        { label: "Internal CT L2 Power", sensor: "internal_ct_l2_power_031", unit: "W" },
                        { label: "Internal CT L3 Power", sensor: "internal_ct_l3_power_032", unit: "W" },
                        { label: "Gen Port Power", sensor: "gen_port_power_028", unit: "W" }
                    ]
                }

            }
        }
    }
}
