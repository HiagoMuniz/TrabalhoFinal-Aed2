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
                wordList.append({ "sugestion": results[i] })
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
            width: parent.width
            height: 20
            color: "transparent"

            Text {
                anchors.verticalCenter: parent.verticalCenter
                text: sugestion
            }
        }
    }
}
