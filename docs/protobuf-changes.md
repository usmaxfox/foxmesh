# Protobuf changes

FoxMesh adds three fields to the Meshtastic protobuf definitions. The exact
diff against the protobufs submodule of Meshtastic firmware v2.7.26 is in
[protobuf-changes.patch](protobuf-changes.patch).

## meshtastic/mesh.proto

`NodeInfo` gains:

```proto
bool is_own_node = 16;
```

True if this is one of the user's own nodes. Rebroadcasts from own nodes do
not count as delivery confirmation (implicit ACK) for packets we originate.

Field 16 was chosen because field 14 is taken by `has_xeddsa_signed` in newer
protobuf releases.

## meshtastic/admin.proto

`AdminMessage` gains two oneof variants:

```proto
uint32 set_own_node = 106;
uint32 remove_own_node = 107;
```

Set/remove the own-node mark for the specified node number. Numbers 106/107
were chosen because 105 is taken by `play_ringtone_request` in newer protobuf
releases.

## meshtastic/deviceonly.proto

`NodeInfoLite.bitfield` gains a documented bit:

- LSB 0 — is_key_manually_verified
- LSB 1 — is_muted
- LSB 2 — is_own_node

This is how the own-node mark is stored on device.

## Regenerating

After applying the patch to the `protobufs` submodule, regenerate the nanopb
sources with `bin/regen-protos.sh` in the firmware tree. This repository
already contains the regenerated files that carry real changes:
`firmware/src/mesh/generated/meshtastic/{admin,mesh,deviceonly}.pb.cpp/.h`.
Other generated files differ only by generator-version comments and are
intentionally not included.
