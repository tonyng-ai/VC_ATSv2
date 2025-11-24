#ifndef MACROS_H_
#define MACROS_H_


#define BEGIN_ \
	if (DB != nullptr) \
	{ \
		if (DB->oIsUsingATS == 0) \
			DebugOut() << "oIsUsingATS:" << DB->oIsUsingATS; \
		else { 

#define END_ \
		} \
	} 

#endif //MACROS_H_