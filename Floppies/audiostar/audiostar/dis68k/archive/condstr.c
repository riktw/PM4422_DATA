char conds[][3]=
{
	"t ","f ","hi","ls","cc","cs","ne","eq",
	"vc","vs","pl","mi","ge","lt","gt","le"
};

char *condstr(cond)
{
	return(conds[cond]);
}
