import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import QtQuick.Shapes

Dial {
    id: dial
    anchors.centerIn: parent
    from: -200
    to: 200
    value: 0
    startAngle: -135
    endAngle: 135
    wrap: false
    stepSize: 1

    // Remove isDarkTheme and use Material theme
    Material.theme: Material.System

    property string unit: "%"
    property string label: "Dial Label"
    property int indicatorThickness: 40
    property real radiusFactor: 0.7
    property real thresholdWidth: 8

    // Define thresholds as value ranges with colors (keeping original colors as they're well-designed)
    property var thresholds: [
            { start: -200, end: -150, color: "#E02F44" }, // Red for critical negative (Grafana red)
            { start: -150, end: -50, color: "#FF9830" },  // Orange for warning negative (Grafana orange)
            { start: -50, end: 50, color: "#299c46" },    // Green for normal range (Grafana green)
            { start: 50, end: 150, color: "#FF9830" },    // Orange for warning positive (Grafana orange)
            { start: 150, end: 200, color: "#E02F44" }    // Red for critical positive (Grafana red)
        ]

    background: null
    handle: null

    Behavior on value {
        NumberAnimation { duration: 500; easing.type: Easing.InOutQuad }
    }

    // Convert a value to its corresponding angle
    function getThresholdAngle(value) {
        return startAngle + (value - from) / (to - from) * (endAngle - startAngle);
    }

    contentItem: Item {
        width: dial.width
        height: dial.implicitHeight

        Item {
            id: dialVisual
            width: dial.width
            height: dial.height
            anchors.top: parent.top

            // Background arc (270° clockwise from top-left to bottom-left)
            Shape {
                anchors.fill: parent
                ShapePath {
                    strokeWidth: dial.indicatorThickness
                    strokeColor: Material.theme === Material.Dark ?
                                Material.color(Material.Grey, Material.Shade700) :
                                Material.color(Material.Grey, Material.Shade300)
                    capStyle: ShapePath.FlatCap
                    fillColor: "transparent"

                    // Smooth color transition
                    Behavior on strokeColor {
                        ColorAnimation { duration: 200 }
                    }

                    PathAngleArc {
                        centerX: dial.width / 2
                        centerY: dial.height / 2
                        radiusX: (dial.width / 2 - 10) * dial.radiusFactor
                        radiusY: (dial.width / 2 - 10) * dial.radiusFactor
                        startAngle: -dial.startAngle      // 135°
                        sweepAngle: dial.endAngle - dial.startAngle  // -270° (clockwise)
                    }
                }
            }

            // Threshold regions (keeping original colors as they represent data states)
            Repeater {
                model: dial.thresholds
                Shape {
                    anchors.fill: parent
                    ShapePath {
                        strokeWidth: dial.thresholdWidth
                        strokeColor: modelData.color
                        capStyle: ShapePath.FlatCap
                        fillColor: "transparent"
                        PathAngleArc {
                            centerX: dial.width / 2
                            centerY: dial.height / 2
                            radiusX: (dial.width / 2 - 10) * dial.radiusFactor+indicatorThickness*0.55
                            radiusY: (dial.width / 2 - 10) * dial.radiusFactor+indicatorThickness*0.55
                            startAngle: dial.getThresholdAngle(modelData.start)-90
                            sweepAngle: dial.getThresholdAngle(modelData.end) - dial.getThresholdAngle(modelData.start)
                        }
                    }
                }
            }

            // Value indicator arc (follows clockwise sweep)
            Shape {
                anchors.fill: parent
                id: valueArc
                // Function to get the current threshold color based on value
                function getCurrentColor() {
                    for (let i = 0; i < dial.thresholds.length; i++) {
                        const threshold = dial.thresholds[i];
                        if (dial.value >= threshold.start && dial.value <= threshold.end) {
                            return threshold.color;
                        }
                    }

                    return "#888888"; // Default color if not in any range (shouldn't happen)
                }

                ShapePath {
                    strokeWidth: dial.indicatorThickness
                    strokeColor: valueArc.getCurrentColor()
                    capStyle: ShapePath.FlatCap
                    fillColor: "transparent"
                    PathAngleArc {
                        centerX: dial.width / 2
                        centerY: dial.height / 2
                        radiusX: (dial.width / 2 - 10) * dial.radiusFactor
                        radiusY: (dial.width / 2 - 10) * dial.radiusFactor
                        startAngle: 270      // 135°
                        sweepAngle: (value / 100) * 135/2
                    }
                }
            }

            // Use Label instead of Text for better Material integration
            Label {
                id: valueText
                text: Math.round(dial.value) + dial.unit
                font.pixelSize: 32
                font.bold: true
                color: Material.foreground
                anchors.centerIn: dialVisual
                Material.theme: dial.Material.theme

                // Smooth color transition
                Behavior on color {
                    ColorAnimation { duration: 200 }
                }
            }

            // Label at the bottom - using Label component
            Label {
                id: labelText
                text: dial.label
                font.pixelSize: 32
                font.bold: true
                color: Material.theme === Material.Dark ?
                       Material.color(Material.Grey, Material.Shade200) :
                       Material.color(Material.Grey, Material.Shade700)
                anchors {
                    horizontalCenter: dialVisual.horizontalCenter
                }
                y: (dial.height / 2) + ((dial.width / 2) * dial.radiusFactor/1.5)
                Material.theme: dial.Material.theme

                // Smooth color transition
                Behavior on color {
                    ColorAnimation { duration: 200 }
                }
            }
        }
    }
}
