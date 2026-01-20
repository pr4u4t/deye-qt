import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import QtQuick.Layouts

Pane {
    id: root
    height: 50
    width: 800

    // Better Material background - adapts to theme automatically
    Material.elevation: 1
    // Remove hardcoded Shade50 - let Material handle it
    // Material.background will automatically use appropriate surface color

    // Proper Material spacing
    topPadding: 8
    bottomPadding: 8
    leftPadding: 16
    rightPadding: 16

    RowLayout {
        anchors.fill: parent
        spacing: 20

        // Status indicator with icon for better Material Design
        StatusIndicator {
            id: serverStatus
            status: StatusIndicator.Connecting

            Connections {
                target: InverterRepository

                function onDisconnected() {
                    serverStatus.status = StatusIndicator.Disconnected;
                }

                function onInitialized() {
                    serverStatus.status = StatusIndicator.Connected;
                }
            }

            Component.onCompleted:{
                if(InvertereReopository.isInitialized() === true){
                    serverStatus.status = StatusIndicator.Connected;
                }
            }
        }

        // Spacer
        Item {
            Layout.fillWidth: true
        }

        // Clock component - simplified since it inherits theme automatically
        Clock {
            Layout.alignment: Qt.AlignVCenter
            Layout.preferredWidth: 350
            Layout.preferredHeight: 40


            Material.theme: root.Material.theme

            // Theme inheritance is automatic, so you can remove these:
            // Material.theme: root.Material.theme (inherited automatically)
            // Material.foreground: root.Material.foreground (not needed)
            // Material.background: "transparent" (Clock handles its own background)
        }
    }
}
