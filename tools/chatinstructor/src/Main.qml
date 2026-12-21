import QtCore
import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts

ApplicationWindow {
    id: window
    width: 840
    height: 600
    minimumWidth: 360
    minimumHeight: 440
    visible: true
    title: "ChatInstructor"
    Settings {
        id: preferences
        location: StandardPaths.writableLocation(StandardPaths.AppDataLocation) + "/appearance.ini"
        property string preset: "navy"
    }

    readonly property var presets: ({
        navy: {
            canvas: "#111b29", heading: "#f4f7fb", ink: "#11253a",
            accent: "#17609a", pressed: "#104570", disabledSurface: "#344252",
            disabledInk: "#cbd5df", highlight: "#1773b6", editor: "#e8f3fc",
            tabBar: "#192839", activeTab: "#176eae", idleTab: "#304357",
            error: "#ffb9aa", rowInk: "#102338", selected: "#84bee8",
            copied: "#b9e5c5", unused: "#c4e4fa", outline: "#278ad1",
            hint: "#bac8d7"
        },
        light: {
            canvas: "#f2f5f8", heading: "#182d40", ink: "#142636",
            accent: "#19588a", pressed: "#10436e", disabledSurface: "#dce2e7",
            disabledInk: "#485865", highlight: "#17609a", editor: "#ffffff",
            tabBar: "#e0e8ee", activeTab: "#19588a", idleTab: "#455b70",
            error: "#963423", rowInk: "#162c40", selected: "#b0d8f3",
            copied: "#c2e9cf", unused: "#e0eef8", outline: "#216695",
            hint: "#4d6274"
        },
        contrast: {
            canvas: "#000000", heading: "#ffffff", ink: "#000000",
            accent: "#004c80", pressed: "#002e52", disabledSurface: "#232323",
            disabledInk: "#dddddd", highlight: "#00629d", editor: "#ffffff",
            tabBar: "#111111", activeTab: "#005484", idleTab: "#363636",
            error: "#ffc6a8", rowInk: "#000000", selected: "#ffe281",
            copied: "#98f2ad", unused: "#e6f5ff", outline: "#005284",
            hint: "#eeeeee"
        },
    })
    readonly property string preset: Object.keys(presets).includes(preferences.preset)
                                     ? preferences.preset : "navy"
    readonly property var theme: presets[preset]

    ButtonGroup { id: presetGroup }

    component PresetItem: MenuItem {
        required property string key
        ButtonGroup.group: presetGroup
        checkable: true
        checked: window.preset === key
        onTriggered: {
            preferences.preset = key
            preferences.sync()
        }
    }

    menuBar: MenuBar {
        palette.button: window.theme.tabBar
        palette.buttonText: window.theme.heading
        palette.window: window.theme.editor
        palette.windowText: window.theme.ink
        palette.light: window.theme.unused
        palette.midlight: window.theme.selected
        palette.mid: window.theme.tabBar
        Menu {
            title: "設定"
            Menu {
                title: "配色"
                PresetItem { text: "ネイビー"; key: "navy" }
                PresetItem { text: "ライト"; key: "light" }
                PresetItem { text: "ハイコントラスト"; key: "contrast" }
            }
        }
    }

    color: window.theme.canvas
    palette.windowText: window.theme.heading
    palette.text: window.theme.ink
    palette.button: window.theme.accent
    palette.buttonText: "#ffffff"
    palette.mid: window.theme.pressed
    palette.disabled.button: window.theme.disabledSurface
    palette.disabled.buttonText: window.theme.disabledInk
    palette.highlight: window.theme.highlight
    property list<string> copiedIds: []
    property string selectedId: ""
    readonly property int selectedIndex: store.entryIds.indexOf(selectedId)
    property string editMode: ""
    property string appendDraft: ""

    function beginEdit(mode) {
        appendDraft = editor.text
        editMode = mode
        editor.text = mode === "edit" ? store.entries[selectedIndex] : ""
        editor.forceActiveFocus()
    }

    function endEdit() {
        editMode = ""
        editor.text = appendDraft
        appendDraft = ""
        editor.forceActiveFocus()
    }

    function saveEditor() {
        const changedText = editMode === "edit" && editor.text !== store.entries[selectedIndex]
        let ok
        if (editMode === "edit")
            ok = store.edit(selectedId, editor.text)
        else if (editMode !== "")
            ok = store.insert(selectedId, editMode === "after", editor.text)
        else
            ok = store.append(editor.text)

        saveFailed = !ok
        if (!ok)
            return

        // Locate the new row in the committed order, including any concurrent appends.
        if (editMode === "")
            selectedId = store.entryIds[store.entryIds.length - 1]
        else if (editMode === "before" || editMode === "after")
            selectedId = store.entryIds[selectedIndex + (editMode === "before" ? -1 : 1)]
        else if (changedText)
            copiedIds = copiedIds.filter(id => id !== selectedId)

        if (editMode !== "")
            endEdit()
        else {
            editor.clear()
            editor.forceActiveFocus()
        }
        revealSelection()
    }

    function revealSelection() {
        list.forceLayout()
        list.positionViewAtIndex(selectedIndex, ListView.Contain)
        const row = list.itemAtIndex(selectedIndex)
        if (row && row.height > list.height)
            list.positionViewAtIndex(selectedIndex, ListView.Beginning)
    }

    function moveSelected(step) {
        saveFailed = !store.move(selectedId, step)
        if (!saveFailed)
            revealSelection()
    }
    readonly property bool compact: height < 540
    property bool saveFailed: false
    readonly property bool seminar: tabs.currentIndex === 1

    InstructionStore { id: store }

    Dialog {
        id: confirmDelete
        anchors.centerIn: parent
        width: Math.min(window.width - 40, 460)
        modal: true
        title: "この指示を削除しますか？"
        palette.window: window.theme.editor
        palette.windowText: window.theme.ink
        contentItem: Label {
            text: store.entries[window.selectedIndex] ?? ""
            textFormat: Text.PlainText
            wrapMode: Text.Wrap
            maximumLineCount: 3
            elide: Text.ElideRight
            color: window.theme.ink
        }
        footer: DialogButtonBox {
            Button { text: "キャンセル"; DialogButtonBox.buttonRole: DialogButtonBox.RejectRole }
            Button { text: "削除"; DialogButtonBox.buttonRole: DialogButtonBox.AcceptRole }
        }
        onAccepted: {
            window.saveFailed = !store.remove(window.selectedId)
            if (!window.saveFailed)
                window.selectedId = ""
        }
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: window.compact ? 10 : 20
        spacing: window.compact ? 6 : 14

        TabBar {
            id: tabs
            Layout.fillWidth: true
            background: Rectangle { color: window.theme.tabBar }
            Repeater {
                model: ["登録", "セミナー"]
                TabButton {
                    id: tab
                    required property string modelData
                    width: 130
                    text: modelData
                    contentItem: Text {
                        text: tab.text
                        font.pixelSize: 18
                        color: "white"
                        horizontalAlignment: Text.AlignHCenter
                    }
                    background: Rectangle {
                        implicitHeight: 44
                        radius: 5
                        color: tab.checked ? window.theme.activeTab : window.theme.idleTab
                        border.color: tab.visualFocus ? "white" : color
                    }
                }
            }
        }
        Label {
            visible: !window.seminar
            text: window.editMode === "edit" ? "指示文の編集"
                  : window.editMode === "before" ? "選択した指示の前に追加"
                  : window.editMode === "after" ? "選択した指示の後に追加" : "指示文"
            color: window.palette.windowText
            font.pixelSize: 19
        }
        ScrollView {
            visible: !window.seminar
            Layout.fillWidth: true
            Layout.preferredHeight: window.compact ? 64 : 112
            TextArea {
                id: editor
                Accessible.name: "指示文"
                textFormat: TextEdit.PlainText
                wrapMode: TextEdit.Wrap
                font.pixelSize: 18
                padding: 12
                background: Rectangle { color: window.theme.editor; radius: 6 }
            }
        }
        RowLayout {
            visible: !window.seminar
            Button {
                text: window.editMode === "edit" ? "変更を保存"
                      : window.editMode !== "" ? "追加する" : "登録する"
                enabled: editor.text.trim().length > 0
                onClicked: window.saveEditor()
            }
            Button {
                text: "キャンセル"
                visible: window.editMode !== ""
                onClicked: window.endEdit()
            }
            Label {
                visible: window.saveFailed
                text: "保存できませんでした"
                color: window.theme.error
            }
        }
        Label {
            text: window.seminar ? "指示をクリックしてコピー" : "登録済みの指示"
            color: window.palette.windowText
            font.pixelSize: 19
        }
        Flow {
            Layout.fillWidth: true
            Layout.preferredHeight: implicitHeight
            spacing: 4
            visible: !window.seminar
            enabled: window.selectedIndex >= 0 && window.editMode === ""
            Button { text: "編集"; onClicked: window.beginEdit("edit") }
            Button { text: "削除"; onClicked: confirmDelete.open() }
            Button {
                text: "上へ"
                enabled: window.selectedIndex > 0
                onClicked: window.moveSelected(-1)
            }
            Button {
                text: "下へ"
                enabled: window.selectedIndex < list.count - 1
                onClicked: window.moveSelected(1)
            }
            Button { text: "この前に追加"; onClicked: window.beginEdit("before") }
            Button { text: "この後に追加"; onClicked: window.beginEdit("after") }
        }
        ListView {
            id: list
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true
            spacing: 8
            model: store.entries
            ScrollBar.vertical: ScrollBar { }
            delegate: Button {
                id: row
                required property string modelData
                required property int index
                readonly property string entryId: store.entryIds[index] ?? ""
                readonly property bool copied: window.seminar && window.copiedIds.includes(entryId)
                readonly property bool selected: !window.seminar && window.selectedId === entryId
                width: list.width - 14
                text: modelData
                enabled: window.seminar || window.editMode === ""
                topPadding: window.seminar ? 20 : 9
                bottomPadding: topPadding
                horizontalPadding: 16
                onClicked: {
                    if (!window.seminar) {
                        window.selectedId = entryId
                        return
                    }
                    store.copy(modelData)
                    if (!copied)
                        window.copiedIds = window.copiedIds.concat([entryId])
                }
                contentItem: Text {
                    text: row.modelData
                    textFormat: Text.PlainText
                    wrapMode: Text.Wrap
                    font.pixelSize: window.seminar ? 25 : 17
                    color: window.theme.rowInk
                }
                background: Rectangle {
                    radius: 8
                    color: row.down || row.selected ? window.theme.selected : (row.copied ? window.theme.copied : window.theme.unused)
                    border.width: row.visualFocus || row.selected ? 3 : 0
                    border.color: window.theme.outline
                }
            }
            Label {
                visible: list.count === 0
                text: "登録された指示はありません"
                color: window.theme.hint
            }
        }
    }
}
