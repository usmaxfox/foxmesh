#pragma once

#include "configuration.h"
#include <cstdint>

/**
 * Settings for the Delivery feature: long-interval retransmission of
 * our own text messages (DMs and channel messages) until delivery is
 * confirmed (recipient ACK, or a rebroadcast by a node that is not
 * marked as one of our own nodes) or the give-up time expires.
 *
 * Stored in /prefs/delivery.cfg so they survive reboot.
 */
struct DeliverySettings {
    bool retryEnabled = true;
    uint16_t intervalMin = 5;  // 1, 5, 10, 30 or 60
    uint16_t giveUpHours = 2;  // 1, 2, 6 or 24

    uint32_t intervalMsec() const { return (uint32_t)intervalMin * 60UL * 1000UL; }
    uint32_t giveUpMsec() const { return (uint32_t)giveUpHours * 60UL * 60UL * 1000UL; }
};

/** Snapshot of the delivery retry queue, for the Delivery screen. */
struct DeliveryQueueInfo {
    uint8_t waiting = 0;         // messages currently waiting for confirmation
    bool hasNext = false;        // whether the fields below are valid
    bool nextIsBroadcast = false;
    uint32_t nextTo = 0;         // destination node (DM) 
    uint8_t nextChannel = 0;     // channel index (broadcast)
    uint32_t nextRetryInMsec = 0;
    uint16_t nextAttempt = 0;
};

DeliverySettings &deliverySettings();
void deliverySettingsLoad();
void deliverySettingsSave();
