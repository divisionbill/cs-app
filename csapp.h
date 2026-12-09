#ifndef CSAPP_H
#define CSAPP_H

#define ASSERT_TRUE(n) \
        do { \
                if (!(n)) { \
                        printf("Assertion Failed: %s, line %d\n", #n, __LINE__); \
                } \
		else { \
			printf("Test OK: %s, line %d\n", #n, __LINE__); \
		} \
        } while (0)

#define ASSERT_FALSE(n) (ASSERT_TRUE(!(n)))

#endif // CSAPP_H
