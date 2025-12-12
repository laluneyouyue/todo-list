# CLI版 To-Doリスト管理アプリ 仕様書

## 1. アプリケーション概要
* **名称:** Simple C-Todo
* **目的:** C言語学習用として、タスク（やるべきこと）の作成・管理・保存を行うコンソールアプリケーション。
* **動作環境:** Windows / macOS / Linux (標準Cライブラリ `stdio.h`, `stdlib.h`, `string.h` 等のみ使用)

---

## 2. 機能要件 (Functional Requirements)

### 2.1 メイン機能 (CRUD)
1.  **タスクの追加 (Add):**
    * ユーザーがタイトルを入力し、新しいタスクをリストに追加する。
    * IDは自動採番される。
2.  **タスクの一覧表示 (List):**
    * 全タスクを「ID | ステータス | タイトル」の形式で表示する。
    * ステータスは `[ ]` (未完了) または `[x]` (完了) で表現する。
3.  **完了ステータス更新 (Complete):**
    * IDを指定して、タスクを「完了」状態にする。
4.  **タスクの削除 (Delete):**
    * IDを指定して、タスクをリストから削除する。
    * 削除後、リストの穴詰め処理（シフト）を行う。
5.  **終了 (Exit):**
    * アプリケーションを終了する。

### 2.2 データ永続化 (Persistence)
* **保存:** アプリケーション終了時（または操作ごと）に、データをテキストファイルへ書き出す。
* **読み込み:** アプリケーション起動時に、ファイルが存在すればデータを読み込んでリストを復元する。

---

## 3. データ構造設計 (Data Structures)

### 3.1 定数定義
    #define MAX_TASKS 100       // 最大登録可能数
    #define MAX_TITLE_LEN 100   // タイトルの最大文字数
    #define FILENAME "todo.txt" // 保存ファイル名

### 3.2 タスク構造体
    typedef struct {
        int id;                         // タスクID (1以上の連番)
        char title[MAX_TITLE_LEN + 1];  // タスクの内容
        int is_completed;               // 0: 未完了, 1: 完了
    } Task;

### 3.3 グローバル変数
    Task taskList[MAX_TASKS]; // タスク配列
    int taskCount = 0;        // 現在のタスク数

---

## 4. ユーザーインターフェース (UI)

### 4.1 メインメニュー表示
ループ内で以下のメニューを表示し、ユーザーの入力を待つ。

    === To-Do List App ===
    1. Add Task
    2. View Tasks
    3. Mark as Complete
    4. Delete Task
    5. Save & Exit
    Select option: 

### 4.2 リスト表示イメージ
    ID  | Status | Title
    ----------------------------
    1   | [x]    | Buy milk
    2   | [ ]    | Study C pointers
    3   | [ ]    | Write code

---

## 5. ファイルフォーマット仕様 (CSV形式)

データの保存はCSV（カンマ区切り）形式で行う。

* **ファイル名:** `todo.txt`
* **各行の構成:** `ID,Status,Title`

**ファイル例:**
    1,1,Buy milk
    2,0,Study C pointers
    3,0,Write code

---

## 6. 処理ロジック詳細

### 6.1 アプリ起動時
1. `fopen` でファイルを読み込みモードで開く。
2. `fscanf` や `fgets` を使用して行ごとにデータを解析する。
3. 解析したデータを `taskList` 配列に格納し、`taskCount` を更新する。

### 6.2 タスク削除処理
1. ユーザーから削除対象のIDを受け取る。
2. 配列内をループし、該当IDのインデックス(`target_index`)を探す。
3. `target_index` から `taskCount - 1` までループし、`taskList[i] = taskList[i+1]` で要素を前にずらす。
4. `taskCount` を1減らす。

### 6.3 アプリ終了時
1. `fopen` でファイルを書き込みモード(`w`)で開く。
2. `taskList` の全要素をループし、CSV形式でファイルに書き込む。
3. ファイルを閉じて終了する。