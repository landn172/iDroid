// SPDX-License-Identifier: GPL-3.0-or-later

#include <assert.h>
#include <errno.h>
#include <stdio.h>
#include <sys/kauth.h>
#include <unistd.h>

int main(void) {
  uid_t uid = 71;
  gid_t gid = 72;
  assert(geteuid() == 0);
  assert(pthread_getugid_np(&uid, &gid) == -1 && errno == ESRCH);
  assert(uid == 71 && gid == 72);
  assert(pthread_setugid_np(33, 33) == 0);
  assert(geteuid() == 33 && getegid() == 33);

  assert(pthread_getugid_np(&uid, &gid) == 0 && uid == 33 && gid == 33);

  assert(pthread_setugid_np(34, 34) == -1 && errno == EPERM);
  assert(geteuid() == 33 && getegid() == 33);
  assert(pthread_setugid_np(KAUTH_UID_NONE, KAUTH_GID_NONE) == 0);
  assert(geteuid() == 0 && getegid() == 0);
  assert(pthread_getugid_np(&uid, &gid) == -1 && errno == ESRCH);
  assert(uid == 33 && gid == 33);

  assert(pthread_setugid_np(33, 33) == 0);
  assert(pthread_setugid_np(KAUTH_UID_NONE, 33) == 0);
  assert(geteuid() == 0 && getegid() == 0);
  assert(pthread_setugid_np(KAUTH_UID_NONE, KAUTH_GID_NONE) == -1 && errno == EPERM);

  assert(setuid(33) == 0 && geteuid() == 33);
  assert(pthread_setugid_np(34, 34) == -1 && errno == EPERM);
  puts("done");
}
