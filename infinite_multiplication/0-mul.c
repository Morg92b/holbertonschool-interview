#include "holberton.h"
#include <stdlib.h>

/**
 * get_length - returns the length of a string
 * @str: string to measure
 *
 * Return: length of the string
 */
int get_length(char *str)
{
	int length = 0;

	while (str[length] != '\0')
		length++;

	return (length);
}

/**
 * is_digit - checks if a string contains only digits
 * @str: string to check
 *
 * Return: 1 if valid, 0 otherwise
 */
int is_digit(char *str)
{
	int i;

	if (str[0] == '\0')
		return (0);

	for (i = 0; str[i] != '\0'; i++)
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
	}

	return (1);
}

/**
 * print_error - prints Error and exits with status 98
 */
void print_error(void)
{
	_putchar('E');
	_putchar('r');
	_putchar('r');
	_putchar('o');
	_putchar('r');
	_putchar('\n');
	exit(98);
}

/**
 * init_result - initializes the result array
 * @result: array to initialize
 * @size: size of the array
 */
void init_result(char *result, int size)
{
	int i;

	for (i = 0; i < size; i++)
		result[i] = '0';

	result[size] = '\0';
}

/**
 * print_result - prints the multiplication result
 * @result: result string
 * @size: size of the result
 */
void print_result(char *result, int size)
{
	int i = 0;

	while (i < size - 1 && result[i] == '0')
		i++;

	while (result[i] != '\0')
		_putchar(result[i++]);

	_putchar('\n');
}

/**
 * multiply - multiplies two numbers stored as strings
 * @num1: first number
 * @num2: second number
 */
void multiply(char *num1, char *num2)
{
	int len1 = get_length(num1);
	int len2 = get_length(num2);
	int size = len1 + len2;
	int i, j, carry, product;
	char *result;

	result = malloc(size + 1);
	if (result == NULL)
		print_error();

	init_result(result, size);

	for (i = len1 - 1; i >= 0; i--)
	{
		carry = 0;

		for (j = len2 - 1; j >= 0; j--)
		{
			product = (num1[i] - '0') * (num2[j] - '0');
			product += result[i + j + 1] - '0' + carry;
			result[i + j + 1] = (product % 10) + '0';
			carry = product / 10;
		}

		result[i] = carry + '0';
	}

	print_result(result, size);
	free(result);
}

/**
 * check_args - checks the number and validity of arguments
 * @argc: number of arguments
 * @argv: arguments
 */
void check_args(int argc, char **argv)
{
	if (argc != 3)
		print_error();

	if (!is_digit(argv[1]) || !is_digit(argv[2]))
		print_error();
}

/**
 * main - multiplies two positive numbers
 * @argc: number of arguments
 * @argv: arguments
 *
 * Return: 0 on success
 */
int main(int argc, char **argv)
{
	check_args(argc, argv);
	multiply(argv[1], argv[2]);

	return (0);
}
