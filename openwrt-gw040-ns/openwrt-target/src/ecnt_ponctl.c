/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Minimal /dev/pon GPON control & diagnostic utility for EcoNet EN7523 */

#include <errno.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <unistd.h>

#include "../include/ecnt_pon_ioctl.h"

#define PON_DEV_PATH "/dev/pon"

static int do_ior_u32(int fd, unsigned long req, const char *label)
{
	uint32_t val = 0;

	if (ioctl(fd, req, &val) < 0) {
		fprintf(stderr, "[-] ioctl %s (0x%08lx) failed: %s\n",
			label, req, strerror(errno));
		return -1;
	}
	printf("%-28s: 0x%08x (%u)\n", label, val, val);
	return 0;
}

static int do_iow_u32(int fd, unsigned long req, uint32_t val, const char *label)
{
	if (ioctl(fd, req, &val) < 0) {
		fprintf(stderr, "[-] ioctl %s (0x%08lx, %u) failed: %s\n",
			label, req, val, strerror(errno));
		return -1;
	}
	printf("[+] %s <- 0x%08x (%u)\n", label, val, val);
	return 0;
}

static void usage(const char *prog)
{
	fprintf(stderr,
		"Usage: %s <command> [arg]\n"
		"  status          Dump GPON PHY/superframe/response-time/CSR info\n"
		"  gem-dump        Trigger kernel GEM port table dump\n"
		"  tcont-dump      Trigger kernel T-CONT table dump\n"
		"  csr-dump        Trigger kernel GPON CSR dump\n"
		"  state <0..7>    Set GPON activation state (gpon_act_change_gpon_state)\n"
		"  dying-gasp      Send PLOAM dying gasp\n"
		"  stop-silence    Stop GPON ONU silence timer\n",
		prog);
}

int main(int argc, char **argv)
{
	int fd;
	int rc = 0;

	if (argc < 2) {
		usage(argv[0]);
		return 1;
	}

	fd = open(PON_DEV_PATH, O_RDWR);
	if (fd < 0) {
		fprintf(stderr, "[-] Cannot open %s: %s\n", PON_DEV_PATH, strerror(errno));
		return 1;
	}

	if (strcmp(argv[1], "status") == 0) {
		do_ior_u32(fd, ECNT_PHY_IOR_0x01_4, "PHY_STATUS");
		do_ior_u32(fd, ECNT_GPON_IOR_0x34_4, "GPON_RESPONSE_TIME");
		do_ior_u32(fd, ECNT_GPON_IOR_0x35_4, "GPON_SUPERFRAME");
		do_ior_u32(fd, ECNT_GPON_IOR_0x49_4, "GPON_O3O4_PLOAM_CTRL");
		do_ior_u32(fd, ECNT_GPON_IOR_0x3B_4, "GPON_DYING_GASP_NUM");
	} else if (strcmp(argv[1], "gem-dump") == 0) {
		rc = do_ior_u32(fd, ECNT_GPON_IOR_0x0A_4, "GPON_DUMP_GEM_INFO");
	} else if (strcmp(argv[1], "tcont-dump") == 0) {
		rc = do_ior_u32(fd, ECNT_GPON_IOR_0x11_4, "GPON_DUMP_TCONT_INFO");
	} else if (strcmp(argv[1], "csr-dump") == 0) {
		rc = do_ior_u32(fd, ECNT_GPON_IOR_0x08_4, "GPON_DUMP_CSR");
	} else if (strcmp(argv[1], "state") == 0 && argc >= 3) {
		uint32_t st = (uint32_t)strtoul(argv[2], NULL, 0);
		rc = do_iow_u32(fd, ECNT_GPON_IOW_0x04_4, st, "GPON_SET_STATE");
	} else if (strcmp(argv[1], "dying-gasp") == 0) {
		rc = do_iow_u32(fd, ECNT_GPON_IOW_0x52_4, 1, "PLOAM_DYING_GASP");
	} else if (strcmp(argv[1], "stop-silence") == 0) {
		rc = do_iow_u32(fd, ECNT_IF_IOW_0x4F_4, 1, "GPON_STOP_SILENCE");
	} else {
		usage(argv[0]);
		rc = 1;
	}

	close(fd);
	return rc < 0 ? 1 : 0;
}
