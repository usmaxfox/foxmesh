# FoxMesh

FoxMesh is an improved [Meshtastic](https://meshtastic.org) firmware fork by
[usmaxfox](https://github.com/usmaxfox). It keeps full compatibility with the
Meshtastic network and adds features that stock firmware is missing.

The first feature is **Delivery** — honest message delivery for sparse networks
where your own nodes are often the only ones in range.

## The problem Delivery solves

In stock Meshtastic, a channel message is marked "Delivered to mesh" as soon as
*any* neighbor rebroadcasts it (implicit ACK). If that neighbor is your own
roof repeater or a second radio in the same house, the message may never leave
your yard — but the app still shows it as delivered, and the radio stops
retrying. There is also no long-term auto-retry: after a few quick attempts the
message is dropped, even if the recipient comes back online ten minutes later.

## What Delivery adds

- **Own nodes** — mark your own radios (family radios, your roof repeater) as
  "own". They still rebroadcast your packets at full strength, but their
  rebroadcast no longer counts as delivery confirmation. A channel message is
  confirmed only when a *foreign* node rebroadcasts it; a direct message is
  confirmed only by the recipient's ACK.
- **Auto-retry queue** — outgoing text messages (DM and channel) that are not
  confirmed stay in a queue on the radio and are retried at a configurable
  interval (1/5/10/30/60 min) until confirmed or until a give-up deadline
  (1/2/6/24 h). Retries continue without a phone connected. Duplicates are
  suppressed by packet ID, so recipients never see spam.
- **Delivery screen** — a page in the radio's screen rotation showing how many
  own nodes are marked, retry settings, how many messages are waiting, the
  next message in the queue, countdown to the next retry and attempt count.
  Long-press opens the settings menu (Own Nodes picker, DM Retry options).
- **Fox page** — a black-and-white fox face page after the Delivery screen;
  the fox is happy above 25% battery and sleepy (closed eyes, "Zzz") at or
  below 25%. The Delivery screen icon is a bell.

Settings are stored on the device (`/prefs/delivery.cfg`) and survive reboots.
Own-node marks are stored in the NodeDB and also survive reboots and NodeDB
cleanups.

## Tested on

- Elecrow ThinkNode M5 (ESP32-S3), Meshtastic firmware base **v2.7.26.54e0d8d**
- Field test, Dec 29, 2026: a DM sent far from home stayed in the queue
  retrying every 5 minutes and was delivered to the recipient automatically
  on the way back; a channel message likewise waited in the queue and was
  delivered to the mesh once a foreign node was in range — no manual resend.

Other ESP32-S3 / nRF52840 targets will probably build, but only ThinkNode M5
is tested. The Delivery/Fox screens need a display.

## Repository layout

This repository contains the FoxMesh changes on top of Meshtastic 2.7.26, not
the full upstream tree:

- `firmware/src/...` — modified and new source files, paths relative to the
  Meshtastic firmware repository root. Copy them over a clean
  `meshtastic/firmware` checkout at tag `v2.7.26.54e0d8d`.
- `firmware/src/mesh/generated/meshtastic/{admin,mesh,deviceonly}.pb.*` —
  regenerated nanopb files that contain real field changes. Other generated
  files only differ by generator-version comments and are not included.
- `docs/protobuf-changes.md` and `docs/protobuf-changes.patch` — the protobuf
  additions (`NodeInfo.is_own_node = 16`, `AdminMessage.set_own_node = 106`,
  `remove_own_node = 107`, NodeInfoLite bitfield LSB 2).

Prebuilt `.bin` files are not in the repository yet; they will be published in
Releases. For now, build from source.

## Building

Requires [PlatformIO](https://platformio.org). In a Meshtastic firmware
checkout with the FoxMesh files copied over:

```sh
pio run -e thinknode_m5
```

The application image is `.pio/build/thinknode_m5/firmware.bin`.

## Flashing

Use [flasher.meshtastic.org](https://flasher.meshtastic.org) over USB, select
your device, choose the FoxMesh `.bin` as a custom file and flash in
**Update** mode. Do **not** enable Full Erase — Update keeps your settings,
keys and channels. Back up your configuration in the Meshtastic app first.

After flashing: page through the screens to **Delivery**, long-press to open
the menu, mark your other radios under **Own Nodes**, and set the retry
interval under **DM Retry** (5 minutes is a good default).

## Honest limitations

- The retry queue lives in RAM: rebooting the radio drops waiting messages.
- A rebroadcasting node is identified by a single relay byte in the packet
  header (a Meshtastic protocol constraint). A foreign node whose relay byte
  collides with one of your own nodes (~1% with three own nodes) is treated as
  own — the consequence is an extra retry, never a false "delivered".
- The Android app marks a message "Failed to deliver to mesh" after 5 minutes
  in "Sending..." state because it does not know about the queue. Since v4 the
  firmware reports an honest "Relayed, not confirmed by recipient" status when
  a foreign node rebroadcasts a queued DM, which prevents that false failure
  in most cases; in complete isolation the app may still show "Failed" while
  the queue keeps retrying — check the Delivery screen.
- Manual Resend in the app creates a new packet; the old queue entry keeps
  retrying until confirmed or expired, so a duplicate may appear. Fix planned.
- Own-node protection works on the sending radio: it must run FoxMesh and have
  the own nodes marked. A stock-firmware radio still counts any rebroadcast
  as delivery.
- This is a personal fork. It tracks Meshtastic 2.7.26; rebasing onto newer
  upstream releases is manual work.

## License

GPL-3.0, same as Meshtastic. See [LICENSE](LICENSE). FoxMesh is not affiliated
with the Meshtastic project.

---

## По-русски

**FoxMesh** — улучшенная прошивка Meshtastic от
[usmaxfox](https://github.com/usmaxfox). Полностью совместима с сетью
Meshtastic, добавляет то, чего не хватает штатной прошивке.

Первая функция — **Delivery**, честная доставка сообщений для разреженных
сетей, где рядом часто только свои узлы:

- **Свои узлы**: отметь свои рации и крышный ретранслятор как «свои». Они
  продолжают переотправлять пакеты в полную силу, но их переотправка больше не
  считается подтверждением доставки. Сообщение в общий чат подтверждается
  только переотправкой чужого узла, личное — только подтверждением получателя.
- **Автоповтор по очереди**: неподтверждённые сообщения остаются в очереди на
  рации и повторяются с настраиваемым интервалом (1/5/10/30/60 мин) до
  подтверждения или истечения времени сдачи (1/2/6/24 ч), без телефона.
  Дубли отсекаются по номеру пакета.
- **Экран Delivery**: число своих узлов, настройки повтора, сколько сообщений
  ждёт, следующее в очереди, обратный отсчёт и номер попытки. Долгое нажатие
  открывает меню настроек.
- **Страница Fox**: чёрно-белый лисёнок; довольный при заряде выше 25%,
  сонный при 25% и ниже.

Проверено на Elecrow ThinkNode M5, база прошивки Meshtastic v2.7.26.54e0d8d.
Дорожный тест 29 декабря 2026 года: личное сообщение, отправленное далеко от
дома, само повторялось каждые 5 минут и дошло до получателя по дороге домой;
сообщение в общий чат так же дождалось чужого узла и ушло само.

Сборка: PlatformIO, цель `thinknode_m5`, поверх чистого Meshtastic 2.7.26 с
файлами из папки `firmware/`. Прошивка: flasher.meshtastic.org по USB, режим
**Update**, без Full Erase, чтобы сохранить настройки и ключи. Готовые `.bin`
появятся в Releases позже.

Ограничения честно: очередь не переживает перезагрузку рации; переотправивший
узел определяется одним байтом протокола (совпадение с чужим узлом даёт лишнюю
попытку, а не ложное «доставлено»); приложение Android может написать
«Failed» через 5 минут при живой очереди, если вокруг совсем никого нет, —
смотри экран Delivery.

Лицензия GPL-3.0, как у Meshtastic.
