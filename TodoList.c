/*************************************************************************
*　プロジェクト名：Simple C-Todo
*  機能概要　　　：タスクの作成・管理・保存を行うコンソールアプリケーション
*　更新　　　　　：2025/12/07　Y.Kishita　新規作成
**************************************************************************/
/*************************************************************************
* ヘッダファイル
**************************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "TodoList.h"

/*************************************************************************
* 関数定義
**************************************************************************/
/*************************************************************************
* 関数名：ShowMenu()
* 概要　：操作メニューの表示
* 引数　：なし
* 戻り値：なし
**************************************************************************/
void ShowMenu()
{
    printf("\n");
    printf("=== To-Do List App ===\n");
    printf("1. Add Task\n");
    printf("2. View Tasks\n");
    printf("3. Mark as Complete\n");
    printf("4. Delete Task\n");
    printf("5. Save & Exit\n");
    printf("Select option:");
}

/*************************************************************************
*関数名：AddTask()
* 概要　：タスクの追加
* 引数　：Task list[]   タスク配列
         int* count     現在のタスク数へのポインタ
* 戻り値：なし
**************************************************************************/
void AddTask(Task list[], int* count)
{
    size_t len;                     /* 入力された文字数 */

    if (MAX_TASKS <= *count) {      /* タスク最大数を超える場合、終了 */
        printf("No further registrations are possible.\n");
        return;
    }

    list[*count].id = (*count) + 1; /* ID割り当て */

    /* タスク入力を受ける */
    printf("Please enter a task name within %d characters.\n", MAX_TITLE_LEN);
    fgets(list[*count].title, sizeof(list[*count].title), stdin);

    /* 文字列最後尾の改行コード破棄＆NULL文字追加 */
    len = strlen(list[*count].title);
    if (len > 0 && list[*count].title[len - 1] == '\n') {
        list[*count].title[len - 1] = '\0';
    }

    printf("\n");

    list[*count].is_completed = 0;  /* ステータスを未完了にする */
    (*count)++;                     /* タスク数を増やす */

    printf("The task registration was successful.\n");

    return;
}

/*************************************************************************
* 関数名：ListTasks()
* 概要　：タスクの一覧表示
* 引数　：Task list[]   タスク配列
         int count     現在のタスク数
* 戻り値：なし
**************************************************************************/
void ListTask(Task list[], int count)
{
    int i;  /* ループカウンタ */

    printf("ID  | Status | Title\n");
    printf("----------------------------\n");

    /* タスクが登録されていない場合 */
    if (0 == count) {
        printf("There are no tasks.\n");
        return;
    }

    /* リスト表示 */
    for (i = 0; count > i; i++) {
        printf("%d  ", list[i].id);         /* ID */

        if (1 == list[i].is_completed) {    /* 完了ステータス */
            printf(" [x]    ");
        }
        else {
            printf(" [ ]    ");
        }

        printf("%s\n", list[i].title);      /* タスク内容 */
    }

    return;
}

/*************************************************************************
* 関数名：CompleteTask()
* 概要　：完了ステータス更新
* 引数　：Task list[]   タスク配列
         int count     現在のタスク数
* 戻り値：なし
**************************************************************************/
void CompleteTask(Task list[], int count)
{
    int update_id;  /* 更新するタスクのID */

    /* タスクが登録されていない場合 */
    if (0 == count) {
        printf("There are no tasks.\n");
        return;
    }

    /* IDを指定 */
    printf("ID：");
    scanf_s("%d", &update_id);
    printf("\n");

    /* タスクを「完了」状態にする */
    if ((0 < update_id) && (count >= update_id)) {
        list[update_id - 1].is_completed = 1;
        printf("The Task is complete.\n");
    }
    /* 存在しないIDの場合 */
    else {
        printf("The ID is invalid.\n");
    }

    return;
}

/*************************************************************************
* 関数名：DeleteTask()
* 概要　：タスクの削除
* 引数　：Task list[]   タスク配列
         int* count    現在のタスク数へのポインタ
* 戻り値：なし
**************************************************************************/
void DeleteTask(Task list[], int* count)
{
    int del_id; /* 削除するタスクのID */
    int i;      /* ループカウンタ */

    /* タスクが登録されていない場合 */
    if (0 == *count) {
        printf("There are no tasks.\n");
        return;
    }

    /* IDを指定 */
    printf("ID：");
    scanf_s("%d", &del_id);
    printf("\n");
    while (getchar() != '\n');  /* 改行コードを破棄 */

    /* タスクの削除 */
    if ((0 < del_id) && ((*count) >= del_id)) {
        for (i = (del_id - 1); (*count - 1) > i; i++) {
            list[i] = list[i + 1];
            list[i].id -= 1;
        }
        (*count)--;
        printf("Task deleted.\n");
    }
    /* 存在しないIDの場合 */
    else {
        printf("The ID is invalid.\n");
    }
    return;
}

/*************************************************************************
* 関数名：SaveTasks()
* 概要　：タスクの保存
* 引数　：Task list[]   タスク配列
         int count     現在のタスク数
* 戻り値：なし
**************************************************************************/
void SaveTasks(Task list[], int count)
{
    FILE* fp;   /* ファイルポインタ */
    int i;      /* ループカウンタ */

    /* ファイルを開き、CSV形式でデータを書き込む */
    if (0 != fopen_s(&fp, FILENAME, "w")) {         /* エラーチェック */
        printf("The file could not be opened.\n");
        return;
    }
    for (i = 0; count > i; i++) {                   /* 1行ずつ書き込む */
        fprintf(fp, "%d,%d,%s\n", list[i].id, list[i].is_completed, list[i].title);
    }
    fclose(fp); /* ファイルを閉じる */

    printf("Data saved. Exiting...\n");

    return;
}

/*************************************************************************
* 関数名：LoadTasks()
* 概要　：タスクの読み込み
* 引数　：Task list[]   タスク配列
         int* count     現在のタスク数へのポインタ
* 戻り値：なし
**************************************************************************/
void LoadTasks(Task list[], int* count)
{
    FILE* fp;               /* ファイルポインタ */
    char line_buffer[256];  /* バッファ */
    int result;             /* sscanf_sの戻り値 */

    /* ファイルを開き、0件の場合は終了 */
    if (0 != fopen_s(&fp, FILENAME, "r")) {
        return;
    }

    /* ファイル読み込み */
    while (NULL != fgets(line_buffer, sizeof(line_buffer), fp)) {

        /* 100件超えたら終了 */
        if (*count >= MAX_TASKS) {
            break;
        }

        /* 行を分解して構造体に格納 */
        result = sscanf_s(line_buffer, "%d,%d,%[^,\n]",
            &list[*count].id,
            &list[*count].is_completed,
            list[*count].title,
            (unsigned)sizeof(list[*count].title)
        );

        /* 格納が成功したら、次の行へ移動 */
        if (3 == result) {
            (*count)++;
        }
    }

    /* ファイルを閉じる */
    fclose(fp);
    printf("Data loaded.\n");

    return;
}