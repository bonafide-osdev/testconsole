//              ---- main.c ----
// this source code (making up part of the libcon test)
// is copyright 2007-2008 ScottNZ LTD, ALL RIGHTS RESERVED
// this code is covered by the BGL (BFOS Global License)

#include "sys/os.h"
#include "extra/diag.h"
#include "auth/auth.h"
#include "con/con.h"

int main(void){
	set_description("TESTCON");
	if(!auth_init_connect() || !auth_become_user("tester", "imatester")){
		printf("TESTCON: couldn't log in\n");
		return 1;
	}
	const con *myout = con_create("test", (size_2d){ 80, 24 });
	const con *myout2 = con_create("test-2", (size_2d){ 80, 24 });
	if(myout == NULL || myout2 == NULL){
		printf("TESTCON: couldn't create the consoles\n");
		return 1;
	}
	printf("TESTCON: has consoles %u and %u\n", (unsigned)myout->conid.id, (unsigned)myout2->conid.id);
	while(thread_sleep(1000)); // (they last as long as we do)
	return 0;
}
