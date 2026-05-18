# Reforger Lobby Community Integration

The project now includes a dependency on the Reforger Lobby Community mod (`0315131312150202`).

## Modded RPCs
We have modded `PS_PlayableControllerComponent` to intercept critical administrative network traffic:

1.  **`RPC_AdvanceGameState`**: Intercepted to audit manual lobby stage transitions.
2.  **`RPC_SetPlayerPlayable`**: Intercepted to distinguish between personal slotting and administrative assignments.
3.  **`RPC_KickPlayer`**: Intercepted to log kicks performed via the lobby menu.
4.  **`RPC_ForceGameStart`**: Intercepted to log when a GM bypasses the lobby timer.

## Technical Nuances
- **RPC Overriding**: In Enforce Script, modded RPCs MUST re-declare the `[RplRpc]` attribute with the correct flags (e.g., `RplRcver.Server`) to be correctly intercepted by the engine.
- **Dependency**: The `.gproj` file must include the Lobby mod GUID for these modded classes to compile.
