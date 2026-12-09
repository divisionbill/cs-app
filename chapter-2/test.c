#include <stdio.h>
#include "../csapp.h"

int
is_big_endian(void)
{
	int n = 0xAABBCCDD;
	unsigned char *p = (char *)&n;
	int result = p[0] == 0xAA;

	return result;
}

int
is_little_endian(void)
{
	return !is_big_endian();
}

void
test_endianess(void)
{
	ASSERT_TRUE(is_little_endian());
	ASSERT_FALSE(is_big_endian());
}

int
is_equal(int a, int b)
{
	int result = !(a & ~b);
	return result;
}

void
test_bitlevel_equal(void)
{
	ASSERT_TRUE(is_equal(1, 1));
	ASSERT_TRUE(is_equal(0, 0));

	ASSERT_FALSE(is_equal(1, 2));
	ASSERT_FALSE(is_equal(2, 1));
}

int
uadd_ok(unsigned x, unsigned y)
{
	unsigned sum = x + y;
	return sum >= x;
}
 
void
test_unsigned_overflow(void)
{
	ASSERT_TRUE(uadd_ok(0, 0));
	ASSERT_TRUE(uadd_ok(1, 0));
	ASSERT_TRUE(uadd_ok(0, 1));

	ASSERT_FALSE(uadd_ok(0xFFFFFFFF, 0x1));
	ASSERT_FALSE(uadd_ok(0xEEEEEEEE, 0x11111122));
	ASSERT_FALSE(uadd_ok(0x1, 0xFFFFFFFF));
}

void
simulate_bsd_kernel_bug(int maxlen)
{
#define KSIZE 1024u

	int len = KSIZE < maxlen ? KSIZE : maxlen;
	printf("copying %u byte(s) from kernel buffer to user buffer\n", len);
}

int
div16(int x)
{
        int result = x >> 4;
        return result;
}

void
test_right_shift_division(void)
{
	ASSERT_TRUE(div16(16) == 1);
	ASSERT_TRUE(div16(32) == 2);
	ASSERT_FALSE(div16(15) > 0);
}

void
show_bytes(unsigned char *bytes, int size)
{
	printf("0x");
	for (int i = 0; i < size; ++i)
	{
		printf("%X", bytes[i]);
	}
	printf("\n");
}

void
show_long_bytes(long n)
{
	show_bytes((unsigned char*)&n, sizeof(n));
}

void
show_int_bytes(int n)
{
	show_bytes((unsigned char*)&n, sizeof(n));
}

void
show_char_bytes(char n)
{
	show_bytes((unsigned char*)&n, sizeof(n));
}

void
show_double_bytes(double n)
{
	show_bytes((unsigned char*)&n, sizeof(n));
}

void
homework_2_57(void)
{
	char c = 0xAA;
	int  i = 0xAABBCCDD;
	long l = 0xFFAABBCCDDEEFFBB;
	double d = -2.2224;

	show_char_bytes(c);
	show_int_bytes(i);
	show_long_bytes(l);
	show_double_bytes(d);
}

void homework_2_59(void)
{
	int x = 0x89ABCDEF;
	int y = 0x76543210;

	int result = (x & 0x000000FF) | (y & 0xFFFFFF00);
	int expected_result = 0x765432EF;

	ASSERT_TRUE(result == expected_result);
}

unsigned int
replace_byte(unsigned int number, int position, unsigned char byte)
{
	// guard against out of range position
	if (position < 0 || position >= sizeof(number)) return number;

	unsigned int mask = ~(0xFF << (position * 8));
	number = number & mask;

	unsigned int shifted_byte = (unsigned int)byte << (position * 8);
	unsigned int result = number | shifted_byte;

	return result;
}

void
homework_2_60(void)
{
	ASSERT_TRUE(replace_byte(0x12345678, 2 , 0xAB) == 0x12AB5678);
	ASSERT_TRUE(replace_byte(0x12345678, 0 , 0xAB) == 0x123456AB);
}

int
main(void)
{
	homework_2_60();
	
	return 0;
}

