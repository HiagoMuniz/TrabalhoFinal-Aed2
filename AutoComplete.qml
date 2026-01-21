import QtQuick
import QtQuick.Controls

Column {
    width: 300
    spacing: 10

    TextField {
        id: input
        width: parent.width
        placeholderText: "Digite o nome da rua.."

        onTextChanged: {
            var results = myTrie.prefixSearch(text)

            wordList.clear()
            for (var i = 0; i < results.length; i++) {
                wordList.append({
                    "nodeId": results[i].id,
                    "sugestion": results[i].text
                })
            }
        }
    }

    ListView {
        id: resultList
        width: parent.width
        height: 200
        clip: true

        model: ListModel { id: wordList }

        delegate: Rectangle {
            width: ListView.view.width
            height: 30

            color: mouseArea.pressed ? "#d0d0d0" : "transparent"

            Text {
                anchors.verticalCenter: parent.verticalCenter
                anchors.left: parent.left
                anchors.leftMargin: 5
                text: sugestion
            }

            MouseArea {
                id: mouseArea
                anchors.fill: parent

                onClicked: {

                    var lineItem = wordList.get(index)
                    var osmId = lineItem.nodeId

                    input.text = sugestion

                    console.log("ID Selecionado: " + osmId)

                    // Aqui você faria: backend.calcularDijkstra(nodeId)

                    wordList.clear()
                }
            }
        }
    }
}
