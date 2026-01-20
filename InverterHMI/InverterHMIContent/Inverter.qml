import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Window
//import Inverter 1.0

ViewPage {
    id: inverter
    title: "Deye Monitor"
    property string instance: "001" // Instance ID, can be changed programmatically

    // This property will hold the latest sensor data from the backend
    property var sensorData: ({})

    function updateModels(){
        // Only update the currently active item in the StackView
        if (stackView.currentItem && stackView.currentItem.model) {
            updateModel(stackView.currentItem.model);
            stackView.currentItem.model = stackView.currentItem.model;
        }
    }

    function reportReady(name, report){
        console.log("Inverter::reportReady");
        if(name !== inverter.instance){
            console.log(`reportReady for different name: ${name}`);
            return;
        }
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
        //let inv = InverterRepository.find(inverter.instance);
        //console.log(inv);
        repeatingTimer.running = true;
        if(InverterRepository.isInverterConnected(inverter.instance) == false){
            console.log("Inverter is not connected: "+inverter.instance);
            let result = InverterRepository.connectInverter(inverter.instance);
            console.log(`Inverter: ${inverter.instance} connection result: ${result}`);
        }

        InverterRepository.inverterReportReady.connect(reportReady);
        InverterRepository.readInverterReport(inverter.instance);

        //if(sensorData.keys() > 0){
        //    updateModels();
        //}else if(inv.report().keys() > 0){
        //    sensorData = inv.report();
        //    updateModels();
        //}
    }

    Timer {
        id: repeatingTimer
        interval: 15000
        repeat: true
        running: false // starts automatically
        onTriggered: {
            console.log("Inverter::Timer::onTriggered");
            //let inv = InverterRepository.find(inverter.instance);
            //if(inv === null){
            //    console.log("Failed to find inverter: "+inverter.instance);
            //    return;
            //}
            InverterRepository.readInverterReport(inverter.instance);
        }
    }

    ScrollView {
        id: scView
        anchors.fill: parent
        contentWidth: parent.width
        ScrollBar.horizontal.policy: ScrollBar.AlwaysOff

        ColumnLayout {
            id: contentLayout
            width: parent.width

            // TabBar remains at the top
            TabBar {
                id: tabBar
                Layout.fillWidth: true

                TabButton { text: qsTr("Graph")     }
                TabButton { text: qsTr("Overview")  }
                TabButton { text: qsTr("Battery")   }
                TabButton { text: qsTr("Grid")      }
                TabButton { text: qsTr("Solar")     }
                TabButton { text: qsTr("Load")      }
                TabButton { text: qsTr("Inverter")  }
                TabButton { text: qsTr("CT")        }

                function getTabTextByIndex(index) {
                    if (index >= 0 && index < contentChildren.length) {
                        return contentChildren[index].text;
                    }

                    return "";
                }

                function findTabByText(searchText) {
                    for (var i = 0; i < contentChildren.length; i++) {
                        if (contentChildren[i].text === searchText) {
                            return i;
                        }
                    }
                    return -1;
                }

                function switchToTabByText(tabText) {
                    var index = findTabByText(tabText);
                    if (index !== -1) {
                        currentIndex = index;
                        return true;
                    }

                    console.warn("Tab not found:", tabText);
                    return false;
                }
            }

            // StackView will display the selected component
            StackView {
                id: stackView
                Layout.fillWidth: true
                Layout.preferredHeight: Math.max(scView.height - tabBar.height - 10, 400)
                initialItem: graphCard
            }
        }

        // Component definitions remain the same
        Component {
            id: overviewCard
            GaugeGrid {
                id: overviewItem
                width: stackView.width
                height: stackView.height
                //isDarkTheme: root.isDarkTheme
            }
        }

        Component {
            id: graphCard
            InverterGraph {
                id: graphItem
                width: stackView.width
                height: stackView.height
                onSwitchTab: {
                    tabBar.switchToTabByText(elem)
                }
            }
        }

        Component {
            id: batteryCard
            InverterCard {
                id: batteryItem
                title: qsTr("Battery Status")
                model: [
                    { label: qsTr("Battery SOC"), sensor: "battery_capacity_004", unit: "%" },
                    { label: qsTr("Battery Voltage"), sensor: "battery_voltage_008", unit: "V" },
                    { label: qsTr("Battery Power"), sensor: "battery_power_007", unit: "W" },
                    { label: qsTr("Battery Current"), sensor: "battery_current_006", unit: "mA" },
                    { label: qsTr("Battery Temperature"), sensor: "battery_temp_002", unit: "°C" },
                    { label: qsTr("Daily Battery Charge"), sensor: "daily_battery_charge_042", unit: "kWh" },
                    { label: qsTr("Daily Battery Discharge"), sensor: "daily_battery_discharge_043", unit: "kWh" },
                    { label: qsTr("Total Battery Charge"), sensor: "total_battery_charge_048", unit: "kWh" },
                    { label: qsTr("Total Battery Discharge"), sensor: "total_battery_discharge_050", unit: "kWh" }
                ]
            }
        }

        Component {
            id: gridCard
            InverterCard {
                id: gridItem
                title: qsTr("Grid Status")
                model: [
                    { label: qsTr("Grid Voltage L1"), sensor: "grid_voltage_l1_012", unit: "V" },
                    { label: qsTr("Grid Voltage L2"), sensor: "grid_voltage_l2_013", unit: "V" },
                    { label: qsTr("Grid Voltage L3"), sensor: "grid_voltage_l3_014", unit: "V" },
                    { label: qsTr("Current L1"), sensor: "current_l1_009", unit: "A" },
                    { label: qsTr("Current L2"), sensor: "current_l2_010", unit: "A" },
                    { label: qsTr("Current L3"), sensor: "current_l3_011", unit: "A" },
                    { label: qsTr("Total Grid Power"), sensor: "total_grid_power_039", unit: "W" },
                    { label: qsTr("GridSell Power"), sensor: "gridsell_power_029", unit: "W" },
                    { label: qsTr("Daily Energy Bought"), sensor: "daily_energy_bought_044", unit: "kWh" },
                    { label: qsTr("Daily Energy Sold"), sensor: "daily_energy_sold_045", unit: "kWh" },
                    { label: qsTr("Total Energy Bought"), sensor: "total_energy_bought_052", unit: "kWh" },
                    { label: qsTr("Total Energy Sold"), sensor: "total_energy_sold_054", unit: "kWh" }
                ]
            }
        }

        Component {
            id: solarCard
            InverterCard {
                id: solarItem
                title: "Solar Production"
                model: [
                    { label: qsTr("PV1 Voltage"), sensor: "pv1_voltage_018", unit: "V" },
                    { label: qsTr("PV1 Current"), sensor: "pv1_current_020", unit: "A" },
                    { label: qsTr("PV1 Power"), sensor: "pv1_power_022", unit: "W" },
                    { label: qsTr("PV2 Voltage"), sensor: "pv2_voltage_019", unit: "V" },
                    { label: qsTr("PV2 Current"), sensor: "pv2_current_021", unit: "A" },
                    { label: qsTr("PV2 Power"), sensor: "pv2_power_023", unit: "W" },
                    { label: qsTr("Daily Production"), sensor: "daily_production_047", unit: "kWh" },
                    { label: qsTr("Total Production"), sensor: "total_production_057", unit: "kWh" }
                ]
            }
        }

        Component {
            id: loadCard
            InverterCard {
                id: loadItem
                title: "Load Consumption"
                model: [
                    { label: qsTr("Load Voltage L1"), sensor: "load_voltage_l1_015", unit: "V" },
                    { label: qsTr("Load Voltage L2"), sensor: "load_voltage_l2_016", unit: "V" },
                    { label: qsTr("Load Voltage L3"), sensor: "load_voltage_l3_017", unit: "V" },
                    { label: qsTr("Load L1 Power"), sensor: "load_l1_power_036", unit: "W" },
                    { label: qsTr("Load L2 Power"), sensor: "load_l2_power_037", unit: "W" },
                    { label: qsTr("Load L3 Power"), sensor: "load_l3_power_038", unit: "W" },
                    { label: qsTr("Total Load Power"), sensor: "total_load_power_040", unit: "W" },
                    { label: qsTr("Day Load Power"), sensor: "day_load_power_024", unit: "W" },
                    { label: qsTr("Daily Load Consumption"), sensor: "daily_load_consumption_046", unit: "kWh" },
                    { label: qsTr("Total Load Consumption"), sensor: "total_load_consumption_055", unit: "kWh" }
                ]
            }
        }

        Component {
            id: inverterCard
            InverterCard {
                id: invItem
                title: "Inverter Status"
                model: [
                    { label: qsTr("Inverter L1 Power"), sensor: "inverter_l1_power_033", unit: "W" },
                    { label: qsTr("Inverter L2 Power"), sensor: "inverter_l2_power_034", unit: "W" },
                    { label: qsTr("Inverter L3 Power"), sensor: "inverter_l3_power_035", unit: "W" },
                    { label: qsTr("AC Temperature"), sensor: "ac_temp_001", unit: "°C" },
                    { label: qsTr("DC Temperature"), sensor: "dc_temp_003", unit: "°C" },
                    { label: qsTr("Total Active IN Power"), sensor: "total_active_in_power_041", unit: "W" }
                ]
            }
        }

        Component {
            id: ctCard
            InverterCard {
                id: ctItem
                title: "CT Sensors"
                model: [
                    { label: qsTr("External CT L1 Power"), sensor: "external_ct_l1_power_025", unit: "W" },
                    { label: qsTr("External CT L2 Power"), sensor: "external_ct_l2_power_026", unit: "W" },
                    { label: qsTr("External CT L3 Power"), sensor: "external_ct_l3_power_027", unit: "W" },
                    { label: qsTr("Internal CT L1 Power"), sensor: "internal_ct_l1_power_030", unit: "W" },
                    { label: qsTr("Internal CT L2 Power"), sensor: "internal_ct_l2_power_031", unit: "W" },
                    { label: qsTr("Internal CT L3 Power"), sensor: "internal_ct_l3_power_032", unit: "W" },
                    { label: qsTr("Gen Port Power"), sensor: "gen_port_power_028", unit: "W" }
                ]
            }
        }

        Connections {
            target: tabBar
            function onCurrentIndexChanged() {
                const items = [graphCard, overviewCard, batteryCard, gridCard, solarCard, loadCard, inverterCard, ctCard];
                stackView.replace(items[tabBar.currentIndex]);

                // Update the newly loaded item with current data
                updateModels();
            }
        }
    }
}
