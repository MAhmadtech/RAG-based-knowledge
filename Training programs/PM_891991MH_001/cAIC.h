#pragma once

class cAIC
{
public:
	cAIC(void);
	~cAIC(void);
	void scan_tessID(void);
	bool AIC_Bypass;
	int checkstat(void);
	void shellexec(void);
	void add_count(void);
	bool bClose;
	void onTestExit(int test_location, int PROBETEST, USER_SWITCHES user_switches_t);
	void onOnTestStartup(int test_location, int PROBETEST, USER_SWITCHES user_switches_t);
	bool onOnTestInit(int test_location, int PROBETEST, USER_SWITCHES user_switches_t);
	void onUserInitEnd(USER_SWITCHES user_switches_t);
	void onUserInit(void);
};
