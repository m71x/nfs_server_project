#ifndef _NFS_PROT_H
#define _NFS_PROT_H

#include <rpc/rpc.h>
#include <stdint.h>

#define NFS_PROGRAM 100003
#define NFS_VERSION 2
#define NFSPROC_NULL 0
#define NFSPROC_GETATTR 1
#define NFSPROC_LOOKUP 2
#define NFSPROC_READ 3

// Define the types as per NFS v2 protocol, using basic types.
// We define fhandle as fixed-size array of 32 bytes.
typedef char fhandle[32];
// We define string as a pointer to char, and the XDR routine will handle the length.
typedef char *string;

// File attributes
struct fattr {
    u_short  type;
    u_short  mode;
    u_short  nlink;
    u_short  uid;
    u_short  gid;
    u_short  rdev;
    u_int    size;
    u_int    blocksize;
    u_int    blocks;
    u_int    atime;
    u_int    mtime;
    u_int    ctime;
};

// SATTR arguments for setattr (we don't use it, but we define for completeness)
struct sattr {
    u_int    mode;
    u_int    uid;
    u_int    gid;
    u_int    size;
    u_int    atime;
    u_int    mtime;
};

struct sattrargs {
    fhandle  file;
    sattr    attributes;
    bool_t   guard;
    u_int    mode;
    u_int    uid;
    u_int    gid;
    u_int    size;
    u_int    atime;
    u_int    mtime;
};

// DIRPARGS for lookup, remove, rename, etc.
struct diropargs {
    fhandle  dir;
    string   name;
};

// DIROPROS for lookup, etc.
struct diropres {
    int      status; // We use int for the enum statstatus
    union {
        struct {
            fhandle     file;
            fattr       attributes;
        } ok;
    } dirs;
};

// READ arguments
struct readargs {
    fhandle  file;
    u_int    offset;
    u_int    count;
    u_int    totalcount;
};

// READ results
struct readres {
    int      status; // We use int for the enum statstatus
    union {
        struct {
            fattr       attributes;
            string      data;
        } ok;
    } reply;
};

// We define the statstatus as an int, and the constants.
#define NFS_OK 0
#define NFSERR_PERM 1
#define NFSERR_NOENT 2
#define NFSERR_IO 5
#define NFSERR_NXIO 6
#define NFSERR_ACCES 13
#define NFSERR_EXIST 17
#define NFSERR_NODEV 19
#define NFSERR_NOTDIR 20
#define NFSERR_ISDIR 21
#define NFSERR_FBIG 27
#define NFSERR_NOSPC 28
#define NFSERR_ROFS 30
#define NFSERR_NAMETOOLONG 36
#define NFSERR_NOTEMPTY 39
#define NFSERR_DQUOT 69
#define NFSERR_STALE 70
#define NFSERR_REMOTE 71

#endif // _NFS_PROT_H