const NFS_PORT = 2049;

typedef opaque fhandle[32];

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

struct diropargs {
    fhandle  dir;
    string   name<255>;
};

struct diropres {
    statstatus  status;
    union switch (status) {
        case NFS_OK:
            struct {
                fhandle     file;
                fattr       attributes;
            } ok;
        default:
            void;
    } dirs;
};

struct readargs {
    fhandle  file;
    u_int    offset;
    u_int    count;
    u_int    totalcount;
};

struct readres {
    statstatus  status;
    union switch (status) {
        case NFS_OK:
            struct {
                fattr       attributes;
                string      data<>;
            } ok;
        default:
            void;
    } reply;
};

enum statstatus {
    NFS_OK = 0,
    NFSERR_PERM = 1,
    NFSERR_NOENT = 2,
    NFSERR_IO = 5,
    NFSERR_NXIO = 6,
    NFSERR_ACCES = 13,
    NFSERR_EXIST = 17,
    NFSERR_NODEV = 19,
    NFSERR_NOTDIR = 20,
    NFSERR_ISDIR = 21,
    NFSERR_FBIG = 27,
    NFSERR_NOSPC = 28,
    NFSERR_ROFS = 30,
    NFSERR_NAMETOOLONG = 36,
    NFSERR_NOTEMPTY = 39,
    NFSERR_DQUOT = 69,
    NFSERR_STALE = 70,
    NFSERR_REMOTE = 71
};

program NFS_PROGRAM {
    version NFS_VERS {
        void NFSPROC_NULL(void) = 0;
        fattr NFSPROC_GETATTR(fhandle) = 1;
        diropres NFSPROC_LOOKUP(diropargs) = 2;
        readres NFSPROC_READ(readargs) = 3;
    } = 2;
} = 100003;