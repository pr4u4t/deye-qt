import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Shapes

Item {
    property var model: [
        { label: qsTr("Battery"), sensor: "battery_power_001", unit: "W", value: 0 },
        { label: qsTr("Solar"), sensor: "solar_power_002", unit: "W", value: 0 },
        { label: qsTr("Grid"), sensor: "grid_power_003", unit: "W", value: 0 },
        { label: qsTr("Load"), sensor: "load_power_004", unit: "W", value: 0 }
    ]
    anchors.fill: parent
        id: root
        signal switchTab(string elem)

        // Simulated sensor values (now from model objects)
        property int batteryPower: model[0] && model[0].value !== undefined ? model[0].value : 0
        property int solarPower: model[1] && model[1].value !== undefined ? model[1].value : 0
        property int gridPower: model[2] && model[2].value !== undefined ? model[2].value : 0
        property int loadPower: model[3] && model[3].value !== undefined ? model[3].value : 0

        property int speedFactor: 250
        property var dashPattern: [6,6]
        property int strokeWidth: 4

        // Material theme support
        property color textColor: Material.theme === Material.Dark ? Material.foreground : Material.foreground
        property color backgroundLineColor: Material.theme === Material.Dark ? Qt.darker(Material.background, 1.5) : Qt.darker(Material.background, 1.5)

        function getFlowColor(value) {
            if (value > 50){
                return Material.color(Material.Red, Material.Shade500); // output
            } else if (value < -50) {
                return Material.color(Material.Green, Material.Shade500); // input
            } else {
                return Material.color(Material.Grey, Material.Shade300); // idle
            }
        }

    // Inverter at center
    Item {
        id: inverter
        width: 120
        height: inverterIcon.implicitHeight + inverterText.implicitHeight + 6
        anchors.centerIn: parent

        Image {
            id: inverterIcon
            source: "qrc:/InverterDesktop/icons/inverter.svg"
            anchors.horizontalCenter: parent.horizontalCenter
            width: parent.width
            fillMode: Image.PreserveAspectFit
        }

        Text {
            id: inverterText
            text: "Inverter"
            font.bold: true
            color: root.textColor
            //font.pixelSize: 10
            anchors.top: inverterIcon.bottom
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.topMargin: 4
        }

        MouseArea {
            //id: clickArea
            anchors.fill: parent
            cursorShape: Qt.PointingHandCursor
            hoverEnabled: true

            onClicked: {
                root.switchTab(qsTr("Inverter"))
            }

            // Visual feedback on hover/press
            onEntered: {
                inverter.opacity = 0.8
            }
            onExited: {
                inverter.opacity = 1.0
            }
            onPressed: {
                inverter.scale = 0.95
            }
            onReleased: {
                inverter.scale = 1.0
            }
        }

        // Smooth animations for visual feedback
        Behavior on opacity {
            NumberAnimation { duration: 150 }
        }
        Behavior on scale {
            NumberAnimation { duration: 100 }
        }
    }

    Item {
        id: solar
        width: 80
        height: solarIcon.implicitHeight + solarTextColumn.implicitHeight + 2

        // Centered in upper-left quadrant of parent
        x: parent.width * 0.25 - width / 2
        y: parent.height * 0.25 - height / 2

        Column {
            id: solarTextColumn
            anchors.top: parent.top
            anchors.horizontalCenter: parent.horizontalCenter
            spacing: 0

            Text {
                id: solarLabel
                text: "Solar"
                font.bold: true
                color: root.textColor
            }

            Text {
                text: root.solarPower + " W"
                color: root.textColor
            }
        }

        Image {
            id: solarIcon
            source: "qrc:/InverterDesktop/icons/solar-panel.svg"
            anchors.top: solarTextColumn.bottom
            anchors.topMargin: 2
            anchors.horizontalCenter: parent.horizontalCenter
            width: parent.width
            fillMode: Image.PreserveAspectFit
        }

        MouseArea {
            //id: clickArea
            anchors.fill: parent
            cursorShape: Qt.PointingHandCursor
            hoverEnabled: true

            onClicked: {
                root.switchTab(qsTr("Solar"))
            }

            // Visual feedback on hover/press
            onEntered: {
                solar.opacity = 0.8
            }
            onExited: {
                solar.opacity = 1.0
            }
            onPressed: {
                solar.scale = 0.95
            }
            onReleased: {
                solar.scale = 1.0
            }
        }

        // Smooth animations for visual feedback
        Behavior on opacity {
            NumberAnimation { duration: 150 }
        }
        Behavior on scale {
            NumberAnimation { duration: 100 }
        }
    }

    // Load: vertically below inverter (aligned X)
    Item {
        id: load
        width: 80
        height: loadIcon.implicitHeight + loadTextColumn.implicitHeight + 2

        // Centered in lower-right quadrant of parent
        x: parent.width * 0.75 - width / 2
        y: parent.height * 0.75 - height / 2

        Column {
            id: loadTextColumn
            anchors.top: parent.top
            anchors.horizontalCenter: parent.horizontalCenter
            spacing: 0

            Text {
                id: loadLabel
                text: "Load"
                font.bold: true
                color: root.textColor
            }

            Text {
                text: root.loadPower + " W"
                color: root.textColor
            }
        }

        Image {
            id: loadIcon
            source: "qrc:/InverterDesktop/icons/house.svg"
            anchors.top: loadTextColumn.bottom
            anchors.topMargin: 2
            anchors.horizontalCenter: parent.horizontalCenter
            width: parent.width
            fillMode: Image.PreserveAspectFit
        }

        MouseArea {
            //id: clickArea
            anchors.fill: parent
            cursorShape: Qt.PointingHandCursor
            hoverEnabled: true

            onClicked: {
                root.switchTab(qsTr("Load"))
            }

            // Visual feedback on hover/press
            onEntered: {
                load.opacity = 0.8
            }
            onExited: {
                load.opacity = 1.0
            }
            onPressed: {
                load.scale = 0.95
            }
            onReleased: {
                load.scale = 1.0
            }
        }

        // Smooth animations for visual feedback
        Behavior on opacity {
            NumberAnimation { duration: 150 }
        }
        Behavior on scale {
            NumberAnimation { duration: 100 }
        }
    }



    // Battery: horizontally left of inverter (aligned Y)
    Item {
        id: battery
        width: 80
        height: batteryTextColumn.implicitHeight + batteryIcon.implicitHeight + 2

        // Centered in lower-left quadrant of parent
        x: parent.width * 0.25 - width / 2
        y: parent.height * 0.75 - height / 2

        Column {
            id: batteryTextColumn
            anchors.top: parent.top
            anchors.horizontalCenter: parent.horizontalCenter
            spacing: 0

            Text {
                id: batteryLabel
                text: "Battery"
                font.bold: true
                color: root.textColor
            }

            Text {
                text: root.batteryPower + " W"
                color: root.textColor
            }
        }

        Image {
            id: batteryIcon
            source: "qrc:/InverterDesktop/icons/battery.svg"
            anchors.top: batteryTextColumn.bottom
            anchors.topMargin: 2
            anchors.horizontalCenter: parent.horizontalCenter
            width: parent.width
            fillMode: Image.PreserveAspectFit
        }

        MouseArea {
            //id: clickArea
            anchors.fill: parent
            cursorShape: Qt.PointingHandCursor
            hoverEnabled: true

            onClicked: {
                root.switchTab(qsTr("Battery"))
            }

            // Visual feedback on hover/press
            onEntered: {
                battery.opacity = 0.8
            }
            onExited: {
                battery.opacity = 1.0
            }
            onPressed: {
                battery.scale = 0.95
            }
            onReleased: {
                battery.scale = 1.0
            }
        }

        // Smooth animations for visual feedback
        Behavior on opacity {
            NumberAnimation { duration: 150 }
        }
        Behavior on scale {
            NumberAnimation { duration: 100 }
        }
    }

    // Grid: horizontally right of inverter (aligned Y)
    Item {
        id: grid
        width: 80
        height: gridTextColumn.implicitHeight + gridIcon.implicitHeight + 2

        // Centered in upper-right quadrant of parent
        x: parent.width * 0.75 - width / 2
        y: parent.height * 0.25 - height / 2

        Column {
            id: gridTextColumn
            anchors.top: parent.top
            anchors.horizontalCenter: parent.horizontalCenter
            spacing: 0

            Text {
                id: gridLabel
                text: "Grid"
                font.bold: true
                color: root.textColor
            }

            Text {
                text: root.gridPower + " W"
                color: root.textColor
            }
        }

        Image {
            id: gridIcon
            source: "qrc:/InverterDesktop/icons/electric-tower.svg"
            anchors.top: gridTextColumn.bottom
            anchors.topMargin: 2
            anchors.horizontalCenter: parent.horizontalCenter
            width: parent.width
            fillMode: Image.PreserveAspectFit
        }

        MouseArea {
            //id: clickArea
            anchors.fill: parent
            cursorShape: Qt.PointingHandCursor
            hoverEnabled: true

            onClicked: {
                root.switchTab(qsTr("Grid"))
            }

            // Visual feedback on hover/press
            onEntered: {
                grid.opacity = 0.8
            }
            onExited: {
                grid.opacity = 1.0
            }
            onPressed: {
                grid.scale = 0.95
            }
            onReleased: {
                grid.scale = 1.0
            }
        }

        // Smooth animations for visual feedback
        Behavior on opacity {
            NumberAnimation { duration: 150 }
        }
        Behavior on scale {
            NumberAnimation { duration: 100 }
        }
    }


    // Arrows using Shape
    // Inverter -> Solar
    Item {
        id: solarLine
        // Computed externally to avoid binding issues
        property real solarPathLength: {
            const verticalSegment = solar.y + solar.height + 10 - inverter.y
            const horizontalSegment = solar.x + solar.width / 2 - inverter.x
            const finalVertical = 10
            return Math.abs(verticalSegment) + Math.abs(horizontalSegment) + finalVertical
        }
        property real solarAnimationSpeed: {
            let pwr = Math.abs(root.solarPower);
            if (pwr < 50) return 0; // idle / stop
            let speedFactor = Math.min(Math.max(pwr, 100), 2000); // clamp range
            return solarLine.solarPathLength / (speedFactor / 100); // tune 100
        }

        // Track path length changes to restart animation
        onSolarPathLengthChanged: {
            if (solarAnimation.running) {
                solarAnimation.restart()
            }
        }

        Shape {
            // Static grey background line (solid)
            ShapePath {
                strokeWidth: root.strokeWidth
                strokeColor: root.backgroundLineColor
                fillColor: "transparent"
                strokeStyle: ShapePath.SolidLine
                startX: inverter.x
                startY: inverter.y
                PathLine { x: inverter.x; y: solar.y + solar.height + 10 }
                PathLine { x: solar.x + solar.width / 2; y: solar.y + solar.height + 10 }
                PathLine { x: solar.x + solar.width / 2; y: solar.y + solar.height }
            }
            ShapePath {
                id: solarLinePath
                strokeWidth: root.strokeWidth
                strokeColor: root.getFlowColor(root.solarPower)
                fillColor: "transparent"
                strokeStyle: ShapePath.DashLine
                dashPattern: root.dashPattern
                dashOffset: -solarLine.solarPathLength  // use external property
                startX: inverter.x
                startY: inverter.y
                PathLine { x: inverter.x; y: solar.y + solar.height + 10 }
                PathLine { x: solar.x + solar.width / 2; y: solar.y + solar.height + 10 }
                PathLine { x: solar.x + solar.width / 2; y: solar.y + solar.height }
            }
            NumberAnimation {
                id: solarAnimation
                target: solarLinePath
                property: "dashOffset"
                from: -solarLine.solarPathLength  // Always use current path length
                to: 0
                duration: solarLine.solarAnimationSpeed * root.speedFactor
                easing.type: Easing.Linear
                loops: Animation.Infinite
                running: root.solarPower > 50 || root.solarPower < -50
            }
        }
    }

    // Inverter -> Load
    Item {
        id: loadLine
        // Dynamically compute path length
        property real loadPathLength: {
            const vertical1 = load.y - 10 - (inverter.y + inverter.height)
            const horizontal = load.x + load.width / 2 - (inverter.x + inverter.width)
            const vertical2 = 10
            return Math.abs(vertical1) + Math.abs(horizontal) + vertical2
        }
        // Compute animation speed based on power
        property real loadAnimationSpeed: {
            let pwr = Math.abs(root.loadPower);
            if (pwr < 50) return 0;
            let speedFactor = Math.min(Math.max(pwr, 100), 2000);
            return loadLine.loadPathLength / (speedFactor / 100);
        }

        // Track path length changes to restart animation
        onLoadPathLengthChanged: {
            if (loadAnimation.running) {
                loadAnimation.restart()
            }
        }

        Shape {
            ShapePath {
                strokeWidth: root.strokeWidth
                strokeColor: root.backgroundLineColor
                fillColor: "transparent"
                strokeStyle: ShapePath.SolidLine
                startX: inverter.x + inverter.width
                startY: inverter.y + inverter.height
                PathLine { x: inverter.x + inverter.width; y: load.y - 10 }
                PathLine { x: load.x + load.width / 2; y: load.y - 10 }
                PathLine { x: load.x + load.width / 2; y: load.y }
            }
            ShapePath {
                id: loadLinePath
                strokeWidth: root.strokeWidth
                strokeColor: root.getFlowColor(root.loadPower)
                fillColor: "transparent"
                strokeStyle: ShapePath.DashLine
                dashPattern: root.dashPattern
                dashOffset: -loadLine.loadPathLength
                startX: inverter.x + inverter.width
                startY: inverter.y + inverter.height
                PathLine { x: inverter.x + inverter.width; y: load.y - 10 }
                PathLine { x: load.x + load.width / 2; y: load.y - 10 }
                PathLine { x: load.x + load.width / 2; y: load.y }
            }
            NumberAnimation {
                id: loadAnimation
                target: loadLinePath
                property: "dashOffset"
                from: -loadLine.loadPathLength  // Always use current path length
                to: 0
                duration: loadLine.loadAnimationSpeed * root.speedFactor
                easing.type: Easing.Linear
                loops: Animation.Infinite
                running: Math.abs(root.loadPower) > 50
            }
        }
    }


    // Battery -> Inverter
    Item {
        id: batteryLine
        // Dynamically compute the path length
        property real batteryPathLength: {
            const vertical1 = battery.y - 10 - (inverter.y + inverter.height)
            const horizontal = battery.x + battery.width / 2 - inverter.x
            const vertical2 = 10
            return Math.abs(vertical1) + Math.abs(horizontal) + vertical2
        }
        // Power-based animation speed
        property real batteryAnimationSpeed: {
            let pwr = Math.abs(root.batteryPower);
            if (pwr < 50) return 0;
            let speedFactor = Math.min(Math.max(pwr, 100), 2000);
            return batteryLine.batteryPathLength / (speedFactor / 100);
        }

        // Track path length changes to restart animation
        onBatteryPathLengthChanged: {
            if (batteryAnimation.running) {
                batteryAnimation.restart()
            }
        }

        Shape {
            ShapePath {
                strokeWidth: root.strokeWidth
                strokeColor: root.backgroundLineColor
                fillColor: "transparent"
                strokeStyle: ShapePath.SolidLine
                startX: inverter.x
                startY: inverter.y + inverter.height
                PathLine { x: inverter.x; y: battery.y - 10 }
                PathLine { x: battery.x + battery.width / 2; y: battery.y - 10 }
                PathLine { x: battery.x + battery.width / 2; y: battery.y }
            }
            ShapePath {
                id: batteryLinePath
                strokeWidth: root.strokeWidth
                strokeColor: root.getFlowColor(root.batteryPower)
                fillColor: "transparent"
                strokeStyle: ShapePath.DashLine
                dashPattern: root.dashPattern
                startX: inverter.x
                startY: inverter.y + inverter.height
                PathLine { x: inverter.x; y: battery.y - 10 }
                PathLine { x: battery.x + battery.width / 2; y: battery.y - 10 }
                PathLine { x: battery.x + battery.width / 2; y: battery.y }
                readonly property real pathLength: batteryLine.batteryPathLength
                dashOffset: root.batteryPower >= 0 ? -pathLength : pathLength
            }
            NumberAnimation {
                id: batteryAnimation
                target: batteryLinePath
                property: "dashOffset"
                from: root.batteryPower >= 0 ? -batteryLine.batteryPathLength : batteryLine.batteryPathLength  // Always use current path length
                to: 0
                duration: batteryLine.batteryAnimationSpeed * root.speedFactor
                easing.type: Easing.Linear
                loops: Animation.Infinite
                running: Math.abs(root.batteryPower) > 50
            }
        }
    }


    // Grid -> Inverter
    Item {
        id: gridLine
        // Dynamically compute the path length
        property real gridPathLength: {
            const vertical1 = grid.y + grid.height + 10 - inverter.y
            const horizontal = grid.x + grid.width / 2 - (inverter.x + inverter.width)
            const vertical2 = 10
            return Math.abs(vertical1) + Math.abs(horizontal) + vertical2
        }
        // Power-based animation speed
        property real gridAnimationSpeed: {
            let pwr = Math.abs(root.gridPower);
            if (pwr < 50) return 0;
            let speedFactor = Math.min(Math.max(pwr, 100), 2000);
            return gridLine.gridPathLength / (speedFactor / 100);
        }

        // Track path length changes to restart animation
        onGridPathLengthChanged: {
            if (gridAnimation.running) {
                gridAnimation.restart()
            }
        }

        Shape {
            ShapePath {
                strokeWidth: root.strokeWidth
                strokeColor: root.backgroundLineColor
                fillColor: "transparent"
                strokeStyle: ShapePath.SolidLine
                startX: inverter.x + inverter.width
                startY: inverter.y
                PathLine { x: inverter.x + inverter.width; y: grid.y + grid.height + 10 }
                PathLine { x: grid.x + grid.width / 2; y: grid.y + grid.height + 10 }
                PathLine { x: grid.x + grid.width / 2; y: grid.y + grid.height }
            }
            ShapePath {
                id: gridLinePath
                strokeWidth: root.strokeWidth
                strokeColor: root.getFlowColor(root.gridPower)
                fillColor: "transparent"
                strokeStyle: ShapePath.DashLine
                dashPattern: root.dashPattern
                startX: inverter.x + inverter.width
                startY: inverter.y
                PathLine { x: inverter.x + inverter.width; y: grid.y + grid.height + 10 }
                PathLine { x: grid.x + grid.width / 2; y: grid.y + grid.height + 10 }
                PathLine { x: grid.x + grid.width / 2; y: grid.y + grid.height }
                readonly property real pathLength: gridLine.gridPathLength
                dashOffset: root.gridPower >= 0 ? -pathLength : pathLength
            }
            NumberAnimation {
                id: gridAnimation
                target: gridLinePath
                property: "dashOffset"
                from: root.gridPower >= 0 ? -gridLine.gridPathLength : gridLine.gridPathLength  // Always use current path length
                to: 0
                duration: gridLine.gridAnimationSpeed * root.speedFactor
                easing.type: Easing.Linear
                loops: Animation.Infinite
                running: Math.abs(root.gridPower) > 50
            }
        }
    }
}
