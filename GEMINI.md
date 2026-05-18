# PKs Server Link

**PKs Server Link** is a standalone Arma Reforger mod designed to bridge the gap between the game server and external community infrastructure. It acts as a telemetry and auditing pipeline, broadcasting real-time events to Discord webhooks and preparing data for integration with the community website.

## Core Features

### 1. Lobby & Slotting Telemetry
Captures high-fidelity data on how players are interacting with the mission lobby:
- **Slot Selection:** Distinguishes between personal selection and administrative assignment.
- **Lobby Management:** Tracks stage advancements and administrative kicks.
- **Faction Tracking:** Logs faction keys and slot names for external analytics.

### 2. Administrative Auditing
Provides transparency for Game Master usage:
- **Session Tracking:** Logs when a player enters or exits GM mode.
- **Armavision Filtering:** Intelligently ignores photo-mode (Armavision) sessions to maintain high signal-to-noise in logs.

### 3. High-Reliability Pipeline
Ensures delivery of telemetry even during high-traffic periods:
- **Rate-Limit Mitigation:** Implements a token-bucket algorithm (Burst/Sustain) to respect Discord's API limits.
- **Failure Recovery:** Automatically re-queues and retries messages if the connection is lost or the API is throttled.

## Configuration

The mod is designed to be plug-and-play for mission creators. Server administrators configure the mod via a JSON file in the server's profile directory.

- **File Path:** `$profile:PKsServerLink_Config.json`
- **Format:**
```json
{
  "WebhookUrl": "https://discord.com/api/webhooks/..."
}
```

If the file does not exist, the mod will automatically create a template on the first run.

## Technical Architecture

- **`PK_GMAuditManager`**: Singleton manager that handles JSON serialization, rate-limiting logic, a FIFO message queue, and REST API communication with Discord.
- **GameMode Integration**: A modded `SCR_BaseGameMode` that bootstraps the configuration system.
- **Lobby Hooks**: Modded `PS_PlayableControllerComponent` classes that intercept network requests from the Reforger Lobby Community mod.
- **Editor Management**: Modded `SCR_EditorManagerEntity` that provides authenticated GM session auditing.

## Feature Status Tally

The following features have been implemented and verified in-game for Version 1.0:

### 🌐 Server & Global Events
- [x] **Rate-Limited Pipeline**: Advanced Token-Bucket system to prevent Discord Webhook 429 errors.
- [x] **Intelligent Retries**: Automatic re-queuing of logs if the Discord API returns a temporary error (429/5xx).
- [x] **Discord Unix Timestamps**: All logs use `<t:UNIX:f>` for dynamic local time rendering in Discord.

### 🏛️ Reforger Lobby Community Integration
- [x] **Lobby Stage Advance**: Logs which GM advanced the lobby stage (includes IDs).
- [x] **Slot Assignment**: Logs when a GM moves a player to a slot (includes IDs and Faction).
- [x] **Personal Slotting**: Logs when a player selects their own slot (Telemetry).
- [x] **Lobby Kick**: Logs which GM kicked a player via the lobby menu.

### ⚡ Game Master Monitoring
- [x] **Session Tracking**: Logs when a player enters or exits full Game Master mode.
- [x] **Armavision Filtering**: Automatically detects and ignores "Limited" editor entries (Photo Mode/Armavision) to prevent false-positive logs.

## Source Control
The project is managed via Git.
- **Initialized**: May 2026
- **Status**: Version 1.0 (Streamlined) published.

## Licensing
This project is licensed under the **MIT License**. You are free to use, modify, and distribute the code as you see fit, provided that the original copyright notice and permission notice are included in all copies or substantial portions of the software.

## Naming Conventions
All scripts, classes, and variables in this project use the **`PK_`** prefix to ensure compatibility and prevent naming collisions with the base game or other framework components.
