#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <rpc/rpc.h>
#include <rpc/pmap_clnt.h>
#include "nfs_prot.h"

// Forward declarations of the service routines
void *nfsproc_null_2_svc(void *argp, struct svc_req *rqstp);
int *nfsproc_getattr_2_svc(fhandle *argp, struct svc_req *rqstp);
diropres *nfsproc_lookup_2_svc(diropargs *argp, struct svc_req *rqstp);
readres *nfsproc_read_2_svc(readargs *argp, struct svc_req *rqstp);

// XDR routines for the types we use.
bool_t xdr_fhandle(XDR *xdrs, fhandle *objp) {
    return xdr_opaque(xdrs, (caddr_t)objp, 32);
}

bool_t xdr_fattr(XDR *xdrs, fattr *objp) {
    if (!xdr_u_short(xdrs, &objp->type))
        return FALSE;
    if (!xdr_u_short(xdrs, &objp->mode))
        return FALSE;
    if (!xdr_u_short(xdrs, &objp->nlink))
        return FALSE;
    if (!xdr_u_short(xdrs, &objp->uid))
        return FALSE;
    if (!xdr_u_short(xdrs, &objp->gid))
        return FALSE;
    if (!xdr_u_short(xdrs, &objp->rdev))
        return FALSE;
    if (!xdr_u_int(xdrs, &objp->size))
        return FALSE;
    if (!xdr_u_int(xdrs, &objp->blocksize))
        return FALSE;
    if (!xdr_u_int(xdrs, &objp->blocks))
        return FALSE;
    if (!xdr_u_int(xdrs, &objp->atime))
        return FALSE;
    if (!xdr_u_int(xdrs, &objp->mtime))
        return FALSE;
    if (!xdr_u_int(xdrs, &objp->ctime))
        return FALSE;
    return TRUE;
}

bool_t xdr_sattr(XDR *xdrs, sattr *objp) {
    if (!xdr_u_int(xdrs, &objp->mode))
        return FALSE;
    if (!xdr_u_int(xdrs, &objp->uid))
        return FALSE;
    if (!xdr_u_int(xdrs, &objp->gid))
        return FALSE;
    if (!xdr_u_int(xdrs, &objp->size))
        return FALSE;
    if (!xdr_u_int(xdrs, &objp->atime))
        return FALSE;
    if (!xdr_u_int(xdrs, &objp->mtime))
        return FALSE;
    return TRUE;
}

bool_t xdr_sattrargs(XDR *xdrs, sattrargs *objp) {
    if (!xdr_fhandle(xdrs, &objp->file))
        return FALSE;
    if (!xdr_sattr(xdrs, &objp->attributes))
        return FALSE;
    if (!xdr_bool(xdrs, &objp->guard))
        return FALSE;
    if (!xdr_u_int(xdrs, &objp->mode))
        return FALSE;
    if (!xdr_u_int(xdrs, &objp->uid))
        return FALSE;
    if (!xdr_u_int(xdrs, &objp->gid))
        return FALSE;
    if (!xdr_u_int(xdrs, &objp->size))
        return FALSE;
    if (!xdr_u_int(xdrs, &objp->atime))
        return FALSE;
    if (!xdr_u_int(xdrs, &objp->mtime))
        return FALSE;
    return TRUE;
}

bool_t xdr_diropargs(XDR *xdrs, diropargs *objp) {
    if (!xdr_fhandle(xdrs, &objp->dir))
        return FALSE;
    if (!xdr_string(xdrs, &objp->name, 255))
        return FALSE;
    return TRUE;
}

bool_t xdr_diropres(XDR *xdrs, diropres *objp) {
    if (!xdr_int(xdrs, &objp->status))
        return FALSE;
    switch (objp->status) {
        case NFS_OK:
            if (!xdr_fhandle(xdrs, &objp->dirs.ok.file))
                return FALSE;
            if (!xdr_fattr(xdrs, &objp->dirs.ok.attributes))
                return FALSE;
            break;
        default:
            break;
    }
    return TRUE;
}

bool_t xdr_readargs(XDR *xdrs, readargs *objp) {
    if (!xdr_fhandle(xdrs, &objp->file))
        return FALSE;
    if (!xdr_u_int(xdrs, &objp->offset))
        return FALSE;
    if (!xdr_u_int(xdrs, &objp->count))
        return FALSE;
    if (!xdr_u_int(xdrs, &objp->totalcount))
        return FALSE;
    return TRUE;
}

bool_t xdr_readres(XDR *xdrs, readres *objp) {
    if (!xdr_int(xdrs, &objp->status))
        return FALSE;
    switch (objp->status) {
        case NFS_OK:
            if (!xdr_fattr(xdrs, &objp->reply.ok.attributes))
                return FALSE;
            if (!xdr_string(xdrs, &objp->reply.ok.data, ~0))
                return FALSE;
            break;
        default:
            break;
    }
    return TRUE;
}

// Service routines
void *
nfsproc_null_2_svc(void *argp, struct svc_req *rqstp)
{
    static char  result;
    result = 0;
    return &result;
}

int *
nfsproc_getattr_2_svc(fhandle *argp, struct svc_req *rqstp)
{
    static int  result;
    // For now, we return an error indicating not implemented.
    result = NFSERR_IO; // 5
    return &result;
}

diropres *
nfsproc_lookup_2_svc(diropargs *argp, struct svc_req *rqstp)
{
    static diropres  result;
    result.status = NFSERR_IO; // 5
    return &result;
}

readres *
nfsproc_read_2_svc(readargs *argp, struct svc_req *rqstp)
{
    static readres  result;
    result.status = NFSERR_IO; // 5
    return &result;
}

// Dispatcher function for the NFS program, version 2.
void
nfs_program_2(struct svc_req *rqstp, SVCXPRT *transp)
{
    union {
        fhandle     getattr_2_arg;
        diropargs   lookup_2_arg;
        readargs    read_2_arg;
    } argument;
    union {
        int     getattr_2_res;
        diropres    lookup_2_res;
        readres     read_2_res;
        void*   null_2_res;
    } result;
    xdrproc_t xdr_argument, xdr_result;
    char *(*local)(void *, struct svc_req *);

    switch (rqstp->rq_proc) {
    case NFSPROC_NULL:
        xdr_argument = (xdrproc_t)xdr_void;
        xdr_result = (xdrproc_t)xdr_void;
        local = (char *(*)(void *, struct svc_req *)) nfsproc_null_2_svc;
        break;

    case NFSPROC_GETATTR:
        xdr_argument = (xdrproc_t)xdr_fhandle;
        xdr_result = (xdrproc_t)xdr_int;
        local = (char *(*)(void *, struct svc_req *)) nfsproc_getattr_2_svc;
        break;

    case NFSPROC_LOOKUP:
        xdr_argument = (xdrproc_t)xdr_diropargs;
        xdr_result = (xdrproc_t)xdr_diropres;
        local = (char *(*)(void *, struct svc_req *)) nfsproc_lookup_2_svc;
        break;

    case NFSPROC_READ:
        xdr_argument = (xdrproc_t)xdr_readargs;
        xdr_result = (xdrproc_t)xdr_readres;
        local = (char *(*)(void *, struct svc_req *)) nfsproc_read_2_svc;
        break;

    default:
        svcerr_noproc(transp);
        return;
    }
    memset((char *)&argument, 0, sizeof(argument));
    if (!svc_getargs(transp, xdr_argument, (caddr_t) &argument)) {
        svcerr_decode(transp);
        return;
    }
    // Call the local function and store the result in the appropriate union member.
    switch (rqstp->rq_proc) {
    case NFSPROC_NULL:
        result.null_2_res = (*local)(&argument, rqstp);
        break;
    case NFSPROC_GETATTR:
        result.getattr_2_res = *(*(int *(*)(void *, struct svc_req *))local)(&argument, rqstp);
        break;
    case NFSPROC_LOOKUP:
        result.lookup_2_res = *(*(diropres *(*)(void *, struct svc_req *))local)(&argument, rqstp);
        break;
    case NFSPROC_READ:
        result.read_2_res = *(*(readres *(*)(void *, struct svc_req *))local)(&argument, rqstp);
        break;
    }

    if (rqstp->rq_proc != NFSPROC_NULL) {
        if (!svc_sendreply(transp, xdr_result, (caddr_t) &result)) {
            svcerr_systemerr(transp);
        }
    }
    if (!svc_freeargs(transp, xdr_argument, (caddr_t) &argument)) {
        fprintf(stderr, "%s", "unable to free arguments");
        exit(1);
    }
}

int
main(int argc, char **argv)
{
    SVCXPRT *transp;

    pmap_unset(NFS_PROGRAM, NFS_VERSION);

    transp = svcudp_create(RPC_ANYSOCK);
    if (transp == NULL) {
        fprintf(stderr, "%s", "cannot create udp service.");
        exit(1);
    }

    if (!svc_register(transp, NFS_PROGRAM, NFS_VERSION, nfs_program_2, IPPROTO_UDP)) {
        fprintf(stderr, "%s", "unable to register (NFS_PROGRAM, NFS_VERSION, udp).");
        exit(1);
    }

    transp = svctcp_create(RPC_ANYSOCK, 0, 0);
    if (transp == NULL) {
        fprintf(stderr, "%s", "cannot create tcp service.");
        exit(1);
    }

    if (!svc_register(transp, NFS_PROGRAM, NFS_VERSION, nfs_program_2, IPPROTO_TCP)) {
        fprintf(stderr, "%s", "unable to register (NFS_PROGRAM, NFS_VERSION, tcp).");
        exit(1);
    }

    svc_run();
    fprintf(stderr, "%s", "svc_run returned");
    exit(1);
    /* NOTREACHED */
}