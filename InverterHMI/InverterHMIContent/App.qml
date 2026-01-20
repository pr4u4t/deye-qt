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
    width: Screen.width
    height: Screen.height
    visibility: Window.FullScreen
    id: root
    visible: true
    title: "InverterHMI"
    color: Material.backgroundColor
    // Track input method visibility
    property bool keyboardVisible: Qt.inputMethod.visible

    //
    // Theme state
        property bool isDarkTheme: true
        property string primaryColorName: "Blue"
        property string accentColorName: "Cyan"

        // Apply Material theme
        Material.theme: isDarkTheme ? Material.Dark : Material.Light
        Material.primary: getMaterialColor(primaryColorName)
        Material.accent: getMaterialColor(accentColorName)

        // Save settings when theme changes
        onIsDarkThemeChanged: {
            Material.theme = isDarkTheme ? Material.Dark : Material.Light
            appSettings.setValue("isDarkTheme", isDarkTheme)
        }

        onPrimaryColorNameChanged: {
            Material.primary = getMaterialColor(primaryColorName)
            //appSettings.setValue("primaryColor", primaryColorName)
        }

        onAccentColorNameChanged: {
            Material.accent = getMaterialColor(accentColorName)
            //appSettings.setValue("accentColor", accentColorName)
        }

        function toggleTheme() {
            isDarkTheme = !isDarkTheme
        }

        function getMaterialColor(colorName) {
            switch(colorName) {
                case "Red": return Material.Red
                case "Pink": return Material.Pink
                case "Purple": return Material.Purple
                case "DeepPurple": return Material.DeepPurple
                case "Indigo": return Material.Indigo
                case "Blue": return Material.Blue
                case "LightBlue": return Material.LightBlue
                case "Cyan": return Material.Cyan
                case "Teal": return Material.Teal
                case "Green": return Material.Green
                case "Orange": return Material.Orange
                default: return Material.Blue
            }
        }

    //

    function propagateToSibling(event, view){
        console.log("event propagation");
        var globalPos = mapToGlobal(event.x, event.y);

        // Find the stackView's current item
        var item = view.currentItem;
        if (item) {
            // Map the global position to the stackItem's coordinate space
            var localPos = item.mapFromGlobal(globalPos);

            // Find if there's an interactive element at this position
            var clickTarget = item.childAt(localPos.x, localPos.y);

            // If found and clickable, trigger the click
            if (clickTarget && clickTarget.hasOwnProperty("clicked")) {
                clickTarget.clicked();
            }
        }
    }

    // === Notifications ===
    NotificationManager{
        z: 9999
        id: toastManager
    }

    // === Drawer (side menu) ===
    Drawer {
        id: sideMenu
        width: parent.width * 0.2
        height: parent.height
        edge: Qt.LeftEdge
        closePolicy: Drawer.CloseOnPressOutside


        function pushRequested(url){
            console.log("pushRequested: "+url)
            pushView(url);
        }

        function popRequested(url){
            console.log("popRequested: "+url);
            popView(url);
        }

        function notification(type, msg){
            console.log(`notifictaion: ${type} ${msg}`);
            toastManager.show(msg, null, type)
        }

        function attachSignals(){
            Qt.callLater(() => {
                const item = stackView.currentItem;
                if (item && item.requestPush) {
                    console.log("push connected");
                    item.requestPush.connect(sideMenu.pushRequested);
                } else {
                    console.warn("Could not connect requestPush signal");
                }

                if(item && item.requestPop){
                    console.log("pop connected");
                    item.requestPop.connect(sideMenu.popRequested);
                } else {
                    console.warn("Could not connect requestPop signal");
                }

                if(item && item.notify){
                    console.log("notification connected");
                    item.notify.connect(sideMenu.notification);
                } else {
                    console.warn("Could not connect notification signal");
                }
            });
        }

        function pushView(url){
            console.log("pushView: "+url);
            sideMenu.close();

            // Check if the view already exists
            let existing = stackView.find(item => item.objectName === url);
            if (existing) {
                // Bring the existing view to the front
                stackView.popToItem(existing);
            } else {
                // Push new view and assign its objectName
                stackView.push(url, { objectName: url });
                attachSignals();
            }
        }

        function popView(url){
            console.log("popView: "+url);
            sideMenu.close();
            stackView.pop();
        }

        MouseArea{
            width: root.width-sideMenu.width
            height: sideMenu.height
            z: -1
            // Propagation flags for handling events
            propagateComposedEvents: true
            anchors {
                left: parent.right
            }
            onClicked: (event) => {
                console.log("dimmer clicked");
                sideMenu.close();
                event.accepted = false;
            }
        }

        ColumnLayout {
            width: parent.width
            spacing: 0  // No space between buttons

            TabButton {
                text: "Home"
                icon.name: "go-home"
                Layout.fillWidth: true
                onClicked: {
                    sideMenu.pushView("Inverters.qml");
                    //stackView.replace(Qt.resolvedUrl("Inverters.qml"));
                    //sideMenu.close();
                    //sideMenu.attachSignals();
                }
                icon.source: "qrc:/InverterDesktop/icons/home.svg"
            }

            TabButton {
                text: "Settings"
                icon.name: "settings"
                Layout.fillWidth: true
                onClicked: {
                    sideMenu.pushView("Settings.qml");
                }
                icon.source: "qrc:/InverterDesktop/icons/settings.svg"
            }

            TabButton {
                text: "About"
                icon.name: "help-about"
                Layout.fillWidth: true
                onClicked:{
                    sideMenu.pushView("About.qml");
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
        color: root.isDarkTheme ? Material.color(Material.Grey, Material.Shade800) : Material.color(Material.Grey, Material.Shade100)

        // Left side - Menu button
        ToolButton {
            id: menuButton
            anchors.left: parent.left
            anchors.verticalCenter: parent.verticalCenter
            icon.source: "qrc:/InverterDesktop/icons/menu.svg"
            text: "Menu"
            display: icon.source ? AbstractButton.IconOnly : AbstractButton.TextOnly
            font.pixelSize: 24
            onClicked: sideMenu.open()

            // Material themed button
            Material.foreground: root.isDarkTheme ? Material.color(Material.Grey, Material.Shade100) : Material.color(Material.Grey, Material.Shade800)

            background: Rectangle {
                color: "transparent"
                radius: 4

                // Hover effect
                Rectangle {
                    anchors.fill: parent
                    color: root.isDarkTheme ? Material.color(Material.Grey, Material.Shade700) : Material.color(Material.Grey, Material.Shade200)
                    radius: parent.radius
                    opacity: menuButton.hovered ? 0.1 : 0

                    Behavior on opacity {
                        NumberAnimation { duration: 150 }
                    }
                }
            }
        }

        // Center - Logo (absolutely centered)
        Image {
            source: "qrc:/InverterDesktop/logo.png"
            width: 50
            height: 50
            fillMode: Image.PreserveAspectFit
            anchors.centerIn: parent
        }

        // Right side - Theme switch
        ThemeSwitch {
            anchors.right: parent.right
            anchors.verticalCenter: parent.verticalCenter
            anchors.rightMargin: 8
            checked: root.isDarkTheme
            onToggled: {
                root.isDarkTheme = !root.isDarkTheme
            }
        }
    }

    // StackView as the central widget
    StackView {
        id: stackView
        //anchors.fill: parent

        anchors {
            top: header.bottom
            left: parent.left
            right: parent.right
            bottom: footer.top
        }

        initialItem: "Loading.qml"

        Component.onCompleted:{
            console.log("ready")
            sideMenu.pushView("Inverters.qml")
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
    Footer {
        id: footer
        height: 50
        //color: root.isDarkTheme ? Material.color(Material.Grey, Material.Shade800) : Material.color(Material.Grey, Material.Shade100)
        anchors {
            left: parent.left
            right: parent.right
            bottom: parent.bottom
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

