#ifndef KCUT_TCPMSG_H
#define KCUT_TCPMSG_H

#include "kcut.h"
#include <sys/socket.h>
#include <sys/uio.h>
#include <unistd.h>
#include "kcut_tcpmsg.kh"
#include <errno.h>

// Kernel calls return -errno. Convert to the read()/write() convention.
static inline
int kcut_errno_ret(int ret)
{
  if (ret < 0) {
    errno = -ret;
    return -1;
  }
  return ret;
}

#ifndef SHORTCUT
#define SHORTCUT 1
#endif


#if !SHORTCUT
extern ssize_t ksys_read(int fd, void *buf, size_t count);
extern ssize_t ksys_write(int fd, const void *buf, size_t count);
extern long __sys_sendmsg(int fd, const struct msghdr *msg,
                         unsigned int flags, _Bool forbid_cmsg_compat);
#endif


// ukl inspired shortcut interfaces
struct kcut_tcpmsg_thunk_args {
  struct iovec *iov;
  int fd;
};
  
// thunks for stack switching calls
static inline
void * kcut_tcp_recvmsg_thunk(void *targs) {
  struct kcut_tcpmsg_thunk_args *args = (struct kcut_tcpmsg_thunk_args *)targs;
  int fd = args->fd;
#if SHORTCUT
  struct iovec *iov = args->iov; 
  return (void *)((intptr_t)kcut_tcp_recvmsg(fd, iov));
#else
  return (void*)((intptr_t)ksys_read(fd, args->iov->iov_base, args->iov->iov_len));
#endif

}

void * kcut_tcp_sendmsg_thunk(void *targs) {
  struct kcut_tcpmsg_thunk_args *args = (struct kcut_tcpmsg_thunk_args *)targs;
  int fd = args->fd;

#if SHORTCUT
  struct iovec *iov = args->iov; 
  return (void *)((intptr_t)kcut_tcp_sendmsg(fd, iov));
#else
  return (void*)((intptr_t)ksys_write(fd, args->iov->iov_base, args->iov->iov_len));
#endif
}

// Carries the whole msghdr so every iovec is sent, unlike the single-iovec
// thunk above.
struct kcut_tcpmsg_from_msg_thunk_args {
  const struct msghdr *msg;
  int fd;
  int flags;
};

static inline
void * kcut_tcp_sendmsg_from_msg_thunk(void *targs) {
  struct kcut_tcpmsg_from_msg_thunk_args *args =
      (struct kcut_tcpmsg_from_msg_thunk_args *)targs;

#if SHORTCUT
  return (void *)((intptr_t)kcut_tcp_sendmsg_from_msg(
      args->fd, (const struct user_msghdr *)args->msg, args->flags));
#else
  return (void *)((intptr_t)__sys_sendmsg(args->fd, args->msg, args->flags, 1));
#endif
}

static inline
ssize_t kcut_tcp_read_cpcs_ds(int fd, void *buf, size_t count)
{
  int ret;
  static __thread int kcut_cnt = 0;
  struct iovec iov;
  iov.iov_base = (void *)buf;
  iov.iov_len = count;
  
  if (kcut_cnt) {
    ret = kcut_errno_ret(kcut_tcp_recvmsg(fd, &iov));
    kcut_cnt--;
  } else {
    ret = read(fd, buf, count);
    kcut_cnt = kcut_threshold();
  }
  
  return ret;
}

// read / write compatible interface
static inline
ssize_t kcut_tcp_read_hybrid(int fd, void *buf, size_t count)
{
  int ret;
  struct iovec iov;
  iov.iov_base = (void *)buf;
  iov.iov_len = count;
  
#ifndef BRACKET_PRIV
  static __thread int kcut_cnt = 0;
  if (kcut_cnt) {
#endif
    
#ifdef BRACKET_STACK
    struct kcut_tcpmsg_thunk_args targs = {.fd = fd, .iov = &iov };
    ELEVATE_ME();
    ret = (int)((intptr_t)
		stack_switch_kcall(kcut_tos_offset(),
				   kcut_tcp_recvmsg_thunk, &targs));
    LOWER_ME();
#else
    ELEVATE_ME();
#if SHORTCUT
    ret = kcut_tcp_recvmsg(fd, &iov);
#else
    ret = (int)((intptr_t)ksys_read(fd, iov.iov_base, iov.iov_len));
#endif
    LOWER_ME();
#endif
    ret = kcut_errno_ret(ret);

#ifndef BRACKET_PRIV
    kcut_cnt--;
  } else {
    ret = read(fd, buf, count);
    kcut_cnt = kcut_threshold();
  }
#endif
  
  return ret;
}

static inline
ssize_t kcut_tcp_write_cpcs_ds(int fd, void *buf, size_t count)
{
  int ret;  
  static __thread int kcut_cnt = 0;
  struct iovec iov;
  iov.iov_base = (void *)buf;
  iov.iov_len = count;
  
  if (kcut_cnt) {
    ret = kcut_errno_ret(kcut_tcp_sendmsg(fd, &iov));
    kcut_cnt--;
  } else {
    ret = write(fd, buf, count);
    kcut_cnt = kcut_threshold();
  }
  return ret;  
}


static inline
ssize_t kcut_tcp_write_hybrid(int fd, void *buf, size_t count)
{
  int ret;
  struct iovec iov;
  iov.iov_base = (void *)buf;
  iov.iov_len = count;

#ifndef BRACKET_PRIV
  static __thread int kcut_cnt = 0;
  if (kcut_cnt) {
#endif
    
#ifdef BRACKET_STACK
    struct kcut_tcpmsg_thunk_args targs = {.fd = fd, .iov = &iov };
    ELEVATE_ME();
    ret = (int)((intptr_t)
		stack_switch_kcall(kcut_tos_offset(),
				   kcut_tcp_sendmsg_thunk, &targs));
    LOWER_ME();
#else
    ELEVATE_ME();
#if SHORTCUT
    ret = kcut_tcp_sendmsg(fd, &iov);
#else
    ret = (int)((intptr_t)ksys_write(fd, iov.iov_base, iov.iov_len));
#endif
    LOWER_ME();
#endif
    ret = kcut_errno_ret(ret);

#ifndef BRACKET_PRIV
    kcut_cnt--;
  } else {
    ret = write(fd, buf, count);
    kcut_cnt = kcut_threshold();
  }
#endif
  
  return ret;  
}

static inline
ssize_t kcut_tcp_sendmsg_cpcs_ds(int fd, const struct msghdr *msg, int flags)
{
  flags |= MSG_DONTWAIT;
  int ret;
  static __thread int kcut_cnt = 0;

  if (kcut_cnt) {
    ret = kcut_errno_ret(kcut_tcp_sendmsg_from_msg(
        fd, (const struct user_msghdr *)msg, flags));
    kcut_cnt--;
  } else {
    ret = sendmsg(fd, msg, flags);
    kcut_cnt = kcut_threshold();
  }
  return ret;
}

static inline
ssize_t kcut_tcp_sendmsg_hybrid(int fd, const struct msghdr *msg, int flags)
{
  int ret;
  flags |= MSG_DONTWAIT;
#ifndef BRACKET_PRIV
  static __thread int kcut_cnt = 0;
  if (kcut_cnt) {
#endif
#ifdef BRACKET_STACK
    struct kcut_tcpmsg_from_msg_thunk_args targs = {.msg = msg, .fd = fd,
                                                    .flags = flags };
    ELEVATE_ME();
    ret = (int)(intptr_t)stack_switch_kcall(kcut_tos_offset(),
                                           kcut_tcp_sendmsg_from_msg_thunk,
                                           &targs);
    LOWER_ME();
#else
    ELEVATE_ME();
#if SHORTCUT
    ret = kcut_tcp_sendmsg_from_msg(fd, (const struct user_msghdr *)msg,
                                    flags);
#else
    ret = (int)__sys_sendmsg(fd, msg, flags, 1);
#endif
    LOWER_ME();
#endif
  ret = kcut_errno_ret(ret);

#ifndef BRACKET_PRIV
    kcut_cnt--;
  } else {
    ret = sendmsg(fd, msg, flags);
    kcut_cnt = kcut_threshold();
    return ret;
  }
#endif
  return ret;
}

#ifdef USE_KCUT_TCPMSG_CPCS_DS_FUNCS
#define kcut_tcp_write kcut_tcp_write_cpcs_ds
#define kcut_tcp_read  kcut_tcp_read_cpcs_ds
#define kcut_sendmsg  kcut_tcp_sendmsg_cpcs_ds
#else
#define kcut_tcp_write kcut_tcp_write_hybrid
#define kcut_tcp_read  kcut_tcp_read_hybrid
#define kcut_sendmsg  kcut_tcp_sendmsg_hybrid
#endif

#endif  // KCUT_TCPMSG_H
