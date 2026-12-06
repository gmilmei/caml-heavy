/* $Id: ddr_ext.c,v 7.1 91/05/28 20:50:28 ddr Exp $
 *
 * extensions C pour le make
 *
 * $Log:	ddr_ext.c,v $
 * Revision 7.1  91/05/28  20:50:28  ddr
 * - distrib
 * 
 * Revision 6.2  91/05/27  11:01:12  ddr
 * - sockets
 * 
 * Revision 6.1  91/04/22  13:58:08  ddr
 * - distrib
 */

#include <sys/types.h>
#include <sys/timeb.h>
#include <sys/stat.h>

/*
 * ctime, ctime_ms.
 */

static struct timeb buff;

long ML_ctime()
{
	(void) ftime(&buff);
	return buff.time;
}

short ML_ctime_ms()
{
	return buff.millitm;
}

/*
 * fdate
 */

long ML_fdate(name)
char *name;
{
	struct stat statbuf;
	if (stat(name, &statbuf) == -1) return -1;
	return statbuf.st_mtime;
}
