/*
 * Check wether checksum insertion in Audio* Eproms is correct.
 * (For 27256 eproms)
 */

#include <stdio.h>

main(argc, argv)
char *argv[];
{
	FILE *fh,*fl;
	int i,bit32,sum,chk32;
	char nameh[80], namel[80];

	if (argc != 2) {
		fprintf(stderr, "Usage: chkchksum name\n");
		exit(1);
	}
	strcpy(nameh, argv[1]);
	strcpy(namel, argv[1]);
	strcat(nameh, ".mem.h");
	strcat(namel, ".mem.l");
	if ((fh=fopen(nameh, "r")) == NULL) {
		fprintf(stderr, "chkchksum: cannot read %s\n", nameh);
		exit(1);
        }
	if ((fl=fopen(namel, "r")) == NULL) {
		fprintf(stderr, "chkchksum: cannot read %s\n", namel);
		exit(1);
        }
	sum=0;
	for (i=0; i<0x3fff; i++)
	{
		bit32=fgetc(fh);
		bit32=(bit32<<8)|fgetc(fl);
		bit32=(bit32<<8)|fgetc(fh);
		bit32=(bit32<<8)|fgetc(fl);
		sum+=bit32;
	}
	chk32=fgetc(fh);
	chk32=(chk32<<8)|fgetc(fl);
	chk32=(chk32<<8)|fgetc(fh);
	chk32=(chk32<<8)|fgetc(fl);

	printf("Calculated checksum is 0x%08x, stored checksum is 0x%08x\n",sum,chk32);
	if (sum==chk32)
		puts("Checksum correct\n");
	else
		puts("Checksum incorrect!!\n");
}
