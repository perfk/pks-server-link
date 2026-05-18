# PKs Server Link

**PKs Server Link** is a high-performance telemetry and auditing mod for Arma Reforger. it bridges the gap between your game server and Discord, providing real-time visibility into lobby activity and Game Master usage.

Designed for high-population community servers, it features a robust rate-limiting and retry system to ensure no data is lost during traffic spikes.

## 🚀 Key Features

*   **Lobby Telemetry**: Logs every slot selection, distinguishing between personal choices and administrative assignments.
*   **State Transitions**: Tracks mission progress (Slotting -> Briefing -> Game) with Game Master accountability.
*   **GM Auditing**: Logs when players enter or exit Game Master mode (while intelligently ignoring photo-mode/Armavision entries).
*   **Privacy First**: Automatically obscures internal Player IDs in public logs.
*   **Advanced Reliability**: Uses a dual-bucket rate limiter and a FIFO message queue to respect Discord's API limits without dropping logs.
*   **Dynamic Timestamps**: Uses Discord's native Unix timestamp format to show events in the viewer's local time.

## 🛠️ Server Administrator Setup

The mod is designed to be plug-and-play. Follow these steps to enable the Discord integration:

1.  **Install the Mod**: Add PKs Server Link to your server's mod list.
2.  **Generate Config**: Start your server once with the mod enabled. It will automatically create a configuration template.
3.  **Locate Config**: Go to your server's **profile directory** and find the file named:
    `PKsServerLink_Config.json`
4.  **Add Webhook**: Open the file and paste your Discord Webhook URL into the `WebhookUrl` field:
    ```json
    {
      "WebhookUrl": "https://discord.com/api/webhooks/YOUR_WEBHOOK_HERE"
    }
    ```
5.  **Restart**: Restart your server. You should see a message in Discord once the mod initializes.

## 📦 Dependencies

This mod requires the **Reforger Lobby Community** mod to function correctly.

## 📄 License

This project is licensed under the **MIT License**. You are free to use, modify, and distribute the code for your own communities.

---
*Created by Perfk*
