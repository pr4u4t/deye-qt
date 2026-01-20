import QtQuick
import QtQuick.Controls
//import QtQuick.Layouts 6.8
//import InverterHMI 1.0

Page {
    signal requestPush(string elem)
    signal requestPop(string elem)
    signal notify(string type, string msg)
    //width: Constants.width
    //height: Constants.height
}
