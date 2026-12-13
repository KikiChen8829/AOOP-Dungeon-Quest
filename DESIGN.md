# 勇者是隻貓｜設計決策與試玩紀錄

KikiChen8829 提出遊戲規格、參與試玩並回報問題。Codex 協助整理本文件、實作功能及執行自動測試。下表區分設計與試玩意見、程式實作及驗證方式。

| KikiChen8829 的需求與試玩回饋 | 對應實作 | 驗證方式 |
|---|---|---|
| 規劃六關迷宮、道具、背包與第六關 Boss | 85893e9 | 依序清怪、換層，最後在出口迎戰虛空之王 |
| 試玩時回報 Enter 與空白鍵沒有反應，要求支援滑鼠 | d8ab58a、ee42fc3 | 在注音輸入模式啟動，測試 Enter、Space 和滑鼠操作 |
| 「如果失敗 可以調整成從失敗那關在一次」 | bbb8936 | 失敗後按 R，核對關卡、武器與背包是否恢復到該層起點 |
| 要求依難度設定倒數、增加後段迷宮難度並取消反擊 | 09b48f9、4ad52b7 | 查看各層倒數，重擊時格擋後確認敵人血量不變 |
| 選擇可愛糖果色、米白背景與「勇者是隻貓」名稱 | 22297dc、1b87dfc、76692b4 | 核對視窗、主選單、角色及走道辨識度 |
| 第六關增加補給，試玩後希望難度再降低一點，詢問小魚乾用法 | d4d6b38、b7808d0 | 出口前一格有藥水，每層多 5 秒，右側顯示小魚乾效果 |

## 團隊參與紀錄

組員為 KikiChen8829、shihhhhhan07、xinu0726、nina03300。依 KikiChen8829 提供的團隊紀錄，參與範圍涵蓋試玩、功能規劃、難易度討論、視覺效果、音效與動畫。個人負責的細節可依實際意見、設計稿或試玩結果補入。

## 下一輪團隊分工

以下為預定工作。尚未執行的項目不列為已完成貢獻。每位組員實測後可在自己的紀錄檔填入測試日期、版本、Windows 環境、實際結果與問題重現步驟，再由本人提交。若尚未測試，請保留待測狀態。

| 負責人 | 預定工作與驗收重點 | 建議紀錄檔與英文 Commit 訊息 |
|---|---|---|
| KikiChen8829 | 整合試玩回饋，確認鍵盤、滑鼠與難度調整後的體驗 | [鍵盤與滑鼠操作](docs/playtests/KikiChen8829-keyboard-and-mouse.md) — Record keyboard and mouse playtest feedback |
| shihhhhhan07 | 逐關記錄起始秒數和剩餘時間，檢查碰牆、切換視窗停表及超時後按 R 是否恢復本關 | [迷宮碰撞與倒數計時](docs/playtests/shihhhhhan07-maze-collision-and-timer.md) — Verify maze collision, timers and floor retries |
| xinu0726 | 記錄普通攻擊、重擊格擋前後的雙方 HP，測試滿血喝藥不扣瓶數、小魚乾加 5 秒、F 消耗能量 | [戰鬥與背包](docs/playtests/xinu0726-combat-and-inventory.md) — Verify combat damage and inventory behavior |
| nina03300 | 在另一台 Windows 電腦解壓啟動，記錄縮放比例、中文字型、按鈕位置、背景音樂與 F2 靜音結果 | [Windows 啟動、畫面與音效](docs/playtests/nina03300-windows-display-and-audio.md) — Test Windows launch, display scaling and audio |
