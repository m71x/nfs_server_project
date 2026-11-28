# NFSv2 RPC Prototype

A C++ experiment with ONC RPC registration, XDR data types, and NFSv2 request dispatch. `GETATTR`, `LOOKUP`, and `READ` currently return placeholder I/O errors.

## Build on Linux

Install a C++ compiler and the libtirpc development headers and library. With libtirpc headers in `/usr/include/tirpc`, build the prototype with the following command.

```sh
c++ -I/usr/include/tirpc nfs_server.cpp -ltirpc -o /tmp/nfs-v2-prototype
```

[nfs.x](nfs.x) describes the RPC interface, [nfs_prot.h](nfs_prot.h) defines the local protocol types, and [nfs_server.cpp](nfs_server.cpp) contains the XDR and dispatch code. Service registration uses rpcbind and opens TCP and UDP transports.
