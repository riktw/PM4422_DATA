/* @(#)signal.h	1.1 */
#define	NSIG	18

#define	SIGHUP	1	/* hangup */
#define	SIGINT	2	/* interrupt */
#define	SIGQUIT	3	/* quit */
#define	SIGILL	4	/* illegal instruction (not reset when caught) */
#define	SIGTRAP	5	/* trace trap (not reset when caught) */
#define	SIGTRV	6	/* TRAPV instruction (68000) */
#define	SIGEMA	7	/* 0xAXXX emulation (68000) */
#define	SIGEMF	8	/* 0xFXXX emulation (68000) */
#define	SIGKILL	9	/* kill (cannot be caught or ignored) */
#define	SIGBUS	10	/* bus error */
#define	SIGSEGV	11	/* segmentation violation */
#define	SIGSYS	12	/* bad argument to system call */
#define	SIGPIPE	13	/* write on a pipe with no one to read it */
#define	SIGALRM	14	/* alarm clock */
#define	SIGTERM	15	/* software termination signal */
#define	SIGCHK	16	/* chk instruction (68000) */
#define	SIGZDV	17	/* zero divide (68000) */

#define	SIG_DFL	(int (*)())0
#define	SIG_IGN	(int (*)())1

#define	SIGTRC	SIGTRAP	/* previously defined in sys/param.h */
#define	SIGKIL	SIGKILL	/* previously defined in sys/param.h */
#define	SIGIOT	SIGTRV	/* compatibility with pdp11 */
#define	SIGEMT	SIGEMA	/* compatibility with pdp11 */
#define	SIGFPE	SIGEMF	/* compatibility with pdp11 */

#ifndef KERNEL
int	(*signal())();
#endif KERNEL
