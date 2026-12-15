import QtQuick
import QtQuick.Layouts
import QtQuick.Controls.Basic
import QtMultimedia

ApplicationWindow {
    id: window
    width: 640
    height: 480
    minimumWidth: 200
    minimumHeight: 250
    visible: true
    title: qsTr("Rendering stuff")

    Connections {
        target: ofRenderer
        onFrameRendered: {
            console.debug("FrameRendered!")
        }
    }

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
            spacing: 4
            Button {
                text: "Render 1s of frames ("+fpsSlider.value+ " fps)"
                onClicked: ofRenderer.renderFrames(fpsSlider.value);
            }
            RowLayout {
                CheckBox {
                    text: "Active"
                    checked: true
                    onCheckedChanged: {
                        ofRenderer.setItemProperty("active", checked)
                    }
                }
                Button {
                    text: "Set sink"
                    onClicked: {
                        ofRenderer.setVideoSink(vo.videoSink);
                        enabled=false
                    }
                }
            }

            Slider {
                id: fpsSlider
                from: 16
                to: 60
                stepSize: 1
                value: 30
            }
            Button {
                text: "Get frame"
                property int f: 0
                onClicked: {
                    renderFrame.source="image://rf/"+f;
                    f++;
                }
            }

            Rectangle {
                Layout.fillHeight: true
                Layout.fillWidth: true
                Image {
                    id: renderFrame
                    width: 384
                    height: 216
                    scale: Image.PreserveAspectFit
                }
            }

            Rectangle {
                Layout.fillHeight: true
                Layout.fillWidth: true
                border.color: "red"
                border.width: 2

                VideoOutput {
                    id: vo
                    width: 384
                    height: 216
                    scale: Image.PreserveAspectFit

                    Component.onCompleted: {
                        // ofRenderer.setVideoSink(vo.videoSink);
                    }
                }
            }
        }
    }
}
