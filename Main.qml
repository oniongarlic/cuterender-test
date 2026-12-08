import QtQuick
import QtQuick.Layouts
import QtQuick.Controls.Basic

ApplicationWindow {
    id: window
    width: 640
    height: 480
    minimumWidth: 200
    minimumHeight: 250
    visible: true
    title: qsTr("Rendering stuff")

    GridLayout {
        id: grid
        columns: width < 400 ? 1 : 2
        rowSpacing: 16
        columnSpacing: 16
        anchors.fill: parent

        ColumnLayout {
            Layout.fillHeight: true
            Layout.fillWidth: true
            Layout.alignment: Qt.AlignHCenter | Qt.AlignTop
            Button {
                text: "Render frames"
                onClicked: ofRenderer.renderFrames(30, false);
            }
        }
    }
}
