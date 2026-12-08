import QtQuick

Item {
    id: root
    width: 1920
    height: 1080

    property int r: 0;

    Timer {
        interval: 5
        running: true
        onTriggered: root.r++;
    }

    Rectangle {
        anchors.fill: parent
        color: "transparent"
    }

    Rectangle {
        x: 100
        y: 800
        width: 600
        height: 150

        color: "#cc202020"
        radius: 12

        Text {
            anchors.centerIn: parent
            text: "Rotation is: "+root.r
            color: "white"
            font.pixelSize: 64
        }

        SequentialAnimation on rotation {
            PauseAnimation { duration: 2500 }
            NumberAnimation { from: 0; to: 360; duration: 5000; easing.type: Easing.InOutCubic }
            loops: Animation.Infinite
        }
    }

    Rectangle {
        x: 100
        y: 100
        width: 300
        height: 100

        SequentialAnimation on rotation {
            PauseAnimation { duration: 1500 }
            NumberAnimation { from: 0; to: 360; duration: 3000; easing.type: Easing.InOutCubic }
            loops: Animation.Infinite
        }

        color: "#ccff0000"
        radius: 20
    }

    Rectangle {
        x: 400
        y: 600
        width: 100
        height: 100
        rotation: root.r

        color: "red"
        opacity: 0.5
        radius: 18
    }
}