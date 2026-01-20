import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import QtQuick.Layouts

ViewPage {
    id: root
    width: 800
    height: 800

    // Model definition
    property var model: [
        { label: qsTr("Solar"), sensor: "deye_gen_port_power_028", unit: "W", value: 0 },
        { label: qsTr("Battery"), sensor: "battery_power_007", unit: "W", value: 0 },
        { label: qsTr("Grid"), sensor: "total_grid_power_039", unit: "W", value: 0 },
        { label: qsTr("Load"), sensor: "deye_daily_energy_sold_045", unit: "W", value: 0 }
    ]

    signal switchTab(string elem)

    // Extract values from model with null checks
    property int solarPower: model[0] && model[0].value !== undefined && typeof model[0].value === "number" ? model[0].value : 0
    property int batteryPower: model[1] && model[1].value !== undefined && typeof model[1].value === "number" ? model[1].value : 0
    property int gridPower: model[2] && model[2].value !== undefined && typeof model[2].value === "number" ? model[2].value : 0
    property int loadPower: model[3] && model[3].value !== undefined && typeof model[3].value === "number" ? model[3].value : 0

    // Spacing between gauges
    property real gridSpacing: 16 // Material Design standard spacing

    // Theme-aware colors using Material palette
    readonly property color backgroundColor: Material.backgroundColor
    readonly property color surfaceColor: Material.dialogColor
    readonly property color onSurfaceColor: Material.foregroundColor
    readonly property color dividerColor: Material.frameColor
    readonly property color shadowColor: Material.dropShadowColor

    // Main layout grid that will handle the distribution
    GridLayout {
        id: gaugeGrid
        anchors.fill: parent
        anchors.margins: root.gridSpacing
        columns: 2
        rows: 2
        rowSpacing: root.gridSpacing
        columnSpacing: root.gridSpacing

        // Solar gauge
        Pane {
            Layout.fillWidth: true
            Layout.fillHeight: true
            Material.elevation: 2
            padding: 12

            Gauge {
                anchors.centerIn: parent
                width: Math.min(parent.width - 24, parent.height - 24)
                height: Math.min(parent.width - 24, parent.height - 24)
                label: root.model[0] ? root.model[0].label : "Solar"
                unit: root.model[0] ? root.model[0].unit : "W"
                value: root.solarPower
                Material.theme: root.Material.theme
            }
        }

        // Battery gauge
        Pane {
            Layout.fillWidth: true
            Layout.fillHeight: true
            Material.elevation: 2
            padding: 12

            Gauge {
                anchors.centerIn: parent
                width: Math.min(parent.width - 24, parent.height - 24)
                height: Math.min(parent.width - 24, parent.height - 24)
                label: root.model[1] ? root.model[1].label : "Battery"
                unit: root.model[1] ? root.model[1].unit : "W"
                value: root.batteryPower
                Material.theme: root.Material.theme
            }
        }

        // Grid gauge
        Pane {
            Layout.fillWidth: true
            Layout.fillHeight: true
            Material.elevation: 2
            padding: 12

            Gauge {
                anchors.centerIn: parent
                width: Math.min(parent.width - 24, parent.height - 24)
                height: Math.min(parent.width - 24, parent.height - 24)
                label: root.model[2] ? root.model[2].label : "Grid"
                unit: root.model[2] ? root.model[2].unit : "W"
                value: root.gridPower
                Material.theme: root.Material.theme
            }
        }

        // Load gauge
        Pane {
            Layout.fillWidth: true
            Layout.fillHeight: true
            Material.elevation: 2
            padding: 12

            Gauge {
                anchors.centerIn: parent
                width: Math.min(parent.width - 24, parent.height - 24)
                height: Math.min(parent.width - 24, parent.height - 24)
                label: root.model[3] ? root.model[3].label : "Load"
                unit: root.model[3] ? root.model[3].unit : "W"
                value: root.loadPower
                Material.theme: root.Material.theme
            }
        }
    }
}
