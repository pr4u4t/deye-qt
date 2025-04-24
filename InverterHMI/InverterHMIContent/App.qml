// Copyright (C) 2021 The Qt Company Ltd.
// SPDX-License-Identifier: LicenseRef-Qt-Commercial OR GPL-3.0-only

import QtQuick 6.8
import QtQuick.Controls 6.8
import QtQuick.Layouts 6.8
import QtQuick.VirtualKeyboard 6.8
import QtQuick.VirtualKeyboard.Components 6.8
import QtQuick.VirtualKeyboard.Layouts 6.8
import InverterHMI

Window {
    width: Screen.width*.6
    height: Screen.height*.6
    id: root
    visible: true
    title: "InverterHMI"
    // Track input method visibility
    property bool keyboardVisible: Qt.inputMethod.visible

    // === Drawer (side menu) ===
    Drawer {
        id: sideMenu
        width: parent.width * 0.2
        height: parent.height
        edge: Qt.LeftEdge

        function pushRequested(url){
            console.log("pushHandler:"+url)
            stackView.replace(Qt.resolvedUrl(url));
            attachSignals();
        }

        function attachSignals(){
            Qt.callLater(() => {
                const item = stackView.currentItem;
                if (item && item.requestPush) {
                    item.requestPush.connect(sideMenu.pushRequested);
                } else {
                    console.warn("Could not connect requestPush signal");
                }
            });
        }

        ColumnLayout {
            width: parent.width
            spacing: 0  // No space between buttons

            TabButton {
                text: "Home"
                icon.name: "go-home"
                Layout.fillWidth: true
                onClicked: {
                    stackView.replace(Qt.resolvedUrl("Inverters.qml"));
                    sideMenu.close();
                    sideMenu.attachSignals();
                }
                icon.source: "qrc:/InverterDesktop/icons/home.svg"
            }

            TabButton {
                text: "Settings"
                icon.name: "settings"
                Layout.fillWidth: true
                onClicked: {
                    sideMenu.close();
                    stackView.replace(Qt.resolvedUrl("Settings.qml"));
                    sideMenu.attachSignals();
                }
                icon.source: "qrc:/InverterDesktop/icons/settings.svg"
            }

            TabButton {
                text: "About"
                icon.name: "help-about"
                Layout.fillWidth: true
                onClicked:{
                    sideMenu.close();
                    stackView.replace(Qt.resolvedUrl("About.qml"));
                    sideMenu.attachSignals();
                }
                icon.source: "qrc:/InverterDesktop/icons/about.svg"
            }
        }
    }

    // === Custom Header with Hamburger ===
    Rectangle {
        id: header
        width: parent.width
        height: 50
        color: "#eeeeee"

        RowLayout {
            anchors.fill: parent
            //anchors.margins: 8

            ToolButton {
                icon.source: "qrc:/InverterDesktop/icons/menu.svg"
                font.pixelSize: 24
                onClicked: sideMenu.open()
                background: Rectangle {
                    color: header.color
                }
            }

            /*
            Label {
                text: "My App"
                font.bold: true
                Layout.alignment: Qt.AlignVCenter
                Layout.fillWidth: true
            }
            */
        }
    }

    // StackView as the central widget
    StackView {
        id: stackView
        anchors {
            top: header.bottom
            left: parent.left
            right: parent.right
            bottom: footer.top
        }

        initialItem: "Inverters.qml"

        Component.onCompleted:{
            console.log("ready")
            stackView.currentItem.requestPush.connect(sideMenu.pushRequested)
        }

        // Slide animation for push/replace transitions
        pushEnter: Transition {
            NumberAnimation {
                properties: "x"
                from: stackView.width
                to: 0
                duration: 250
                easing.type: Easing.InOutQuad
            }
        }

        pushExit: Transition {
            NumberAnimation {
                properties: "x"
                from: 0
                to: -stackView.width
                duration: 250
                easing.type: Easing.InOutQuad
            }
        }

        popEnter: Transition {
            NumberAnimation {
                properties: "x"
                from: -stackView.width
                to: 0
                duration: 250
                easing.type: Easing.InOutQuad
            }
        }

        popExit: Transition {
            NumberAnimation {
                properties: "x"
                from: 0
                to: stackView.width
                duration: 250
                easing.type: Easing.InOutQuad
            }
        }
    }

    // === Footer ===
    Rectangle {
        id: footer
        height: 50
        color: "#eeeeee"
        anchors {
            left: parent.left
            right: parent.right
            bottom: parent.bottom
        }

        RowLayout {
            anchors.fill: parent
            anchors.margins: 10
            spacing: 20

            Label {
                text: "Status: OK"
                Layout.alignment: Qt.AlignVCenter
            }

            Item { Layout.fillWidth: true } // spacer
        }
    }

    InputPanel {
        id: keyboard
        z: 100000  // Make sure it's on top of other elements
        width: parent.width  // Full width

        // Important: Make keyboard explicitly visible when input method is visible
        visible: root.keyboardVisible

        // Position at the bottom of the window
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom

        // Add animation for smoother appearance
        states: State {
            name: "visible"
            when: keyboard.visible
            PropertyChanges {
                target: keyboard
                y: root.height - keyboard.height  // Position from the bottom
            }
        }

        transitions: Transition {
            from: ""
            to: "visible"
            reversible: true
            NumberAnimation {
                properties: "y"
                duration: 250
                easing.type: Easing.InOutQuad
            }
        }
    }
}

