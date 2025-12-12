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

int main(void)
{
    Task taskList[MAX_TASKS];   /* タスク配列 */
    int taskCount;			    /* 現在のタスク数 */
    int menuNum;                /* メインメニュー選択番号 */
    int ret;
    int buff;

    taskCount = 0;

    LoadTasks(taskList, &taskCount);/* 現在のタスク一覧を読み込む */

    /* Todo List 起動 */
    while (1) {
        ShowMenu();                 /* メインメニュー表示 */

        ret = scanf_s("%d", &menuNum);    /* ユーザーが入力 */
        printf("\n");

        if (1 != ret) {                   /* エラーチェック */
            printf("Invalid choice. Try again.\n");
            while ((buff = getchar()) != '\n' && buff != EOF);  /* 不要なバッファを破棄 */
            continue;
        }

        while ((buff = getchar()) != '\n' && buff != EOF);  /* 不要なバッファを破棄 */

        switch (menuNum) {
        case 1:
            AddTask(taskList, &taskCount);      /* タスク追加 */
            break;
        
        case 2:
            ListTask(taskList, taskCount);      /* タスク一覧表示 */
            break;

        case 3:
            CompleteTask(taskList, taskCount);  /* 完了ステータス更新 */
            break;

        case 4:
            DeleteTask(taskList, &taskCount);   /* タスクの削除 */
            break;

        case 5:
            SaveTasks(taskList, taskCount);     /* 保存&終了 */
            return 0;                           /* プログラムを終了する */

        default:                                /* 選択肢以外の入力の場合 */
            printf("Invalid choice. Try again.\n");
            printf("\n");
        }
    }
	return 0;
}