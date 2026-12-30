# Changelog

All versions are based on Meshtastic firmware v2.7.26.54e0d8d and tested on
Elecrow ThinkNode M5.

## v4 — 2026-12-29

- Honest app status for queued DMs: when a *foreign* node rebroadcasts a
  queued direct message, the phone now receives a one-time
  "Relayed, not confirmed by recipient" status. The queue keeps retrying
  until the recipient's ACK. This prevents the Android app's built-in
  5-minute "Failed to deliver to mesh" timeout from firing while the queue
  is still alive. Rebroadcasts from own nodes still confirm nothing, and
  intermediate NAKs are suppressed while a message is queued.

## v3 — 2026-12-29

- Delivery screen icon is now a bell.
- New **Fox** page in the screen rotation after Delivery: black-and-white
  fox face, happy above 25% battery (or while charging), sleepy with closed
  eyes and "Zzz" at or below 25%.

## v2 — 2026-12-29

- Direct messages in the retry queue are now confirmed **only** by the
  recipient's ACK. In v1 a neighbor's rebroadcast (e.g. the roof repeater)
  could kill a queued DM. Closed all three paths: implicit ACK generation,
  heard-duplicate retransmission stop, and routing ACK/NAK from anyone other
  than the recipient. Channel messages keep the foreign-rebroadcast rule.
- Field-verified the same day: DM queued while the recipient radio was off,
  delivered automatically after it was switched on.

## v1 — 2026-12-28

- First Delivery firmware.
- Own nodes: mark radios as own (stored in NodeDB bitfield, survives reboot
  and cleanup); their rebroadcasts no longer count as delivery confirmation
  (implicit ACK) for packets we originate.
- Auto-retry queue for outgoing DM and channel text messages: configurable
  interval (1/5/10/30/60 min) and give-up deadline (1/2/6/24 h), defaults
  5 min / 2 h, settings persisted in `/prefs/delivery.cfg`. No NAK is sent to
  the phone while a message is queued, so the app shows "Sending..." instead
  of a false failure.
- Delivery screen in the screen rotation with own-node count, retry settings,
  queue size, next message, retry countdown and attempt count; long-press
  menu with Own Nodes picker and DM Retry settings.
- Protobuf additions: `NodeInfo.is_own_node = 16`,
  `AdminMessage.set_own_node = 106`, `AdminMessage.remove_own_node = 107`,
  NodeInfoLite bitfield LSB 2.
