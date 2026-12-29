//              ---- main.c ----
// this source code (making up part of the libcon test)
// is copyright 2007-2008 Scott Parlane, ALL RIGHTS RESERVED
// this code is covered by the BGL (BFOS Global License)

#include "stdio.h"
#include "string.h"
#include "sys/os.h"
#include "extra/diag.h"
#include "auth/auth.h"
#include "con/con.h"

#define TURN 250 // (ms)

static bool print(const con *c, const char *text){
	return con_writes_s(c, text, strlen(text));
}

// Say how many times we've counted, always at the same place
static bool print_turn(const con *c){
	static unsigned turn = 0;
	char text[32];
	int length = snprintf(text, sizeof(text), "this is block %u", ++turn);
	return con_write_b(c, text, length, (size_2d){ 60, 20 });
}

// Count, on both of them
static bool count(const con *a, const con *b){
	static unsigned i = 0;
	char text[16];
	snprintf(text, sizeof(text), "%u ", i++);
	bool ok = print(a, text);
	snprintf(text, sizeof(text), "%u ", i++);
	return print(b, text) && ok;
}

static void read_keys(const con *c, const char *name){
	con_key key;
	while(con_read_key(c, &key)){
		if(key.value >= ' ' && key.value <= '~' && key.keymasks == 0){
			printf("TESTCON: got a keypress on %s (%c)\n", name, key.value);
		}else{
			printf("TESTCON: got key 0x%x on %s, with 0x%x\n", key.value, name, (unsigned)key.keymasks);
		}
	}
}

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
	bool ok = print(myout, "This is the first console\n") && print(myout2, "This is the second console\n");
	while(ok && thread_sleep(TURN)){ // (they last as long as we do)
		ok = count(myout, myout2) && print_turn(myout2);
		read_keys(myout, "test");
		read_keys(myout2, "test-2");
	}
	printf("TESTCON: can't %s\n", ok ? "sleep" : "print");
	return 1;
}
