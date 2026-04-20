#include<stdio.h>
#include<stdlib.h>
#include<string.h>

size_t stringLen(const char *s) //strlen
{
	size_t res = 0;
	while (*s)
	{
		s++;
		res++;
	}
	return res;
}

void *my_memcpy(void *res, const void *str, size_t len)
{
	if ((res == NULL) || (str == NULL) || (len == 0))
	{
		return NULL;
	}
	char *cstr = (char *)str;
	char *cres = (char *)res;

	for (size_t i = 0; i < len; i++)
	{
		cres[i] = cstr[i];
	}

	return res;
}

char *entStr(const char *prompt) //readline
{
	char buf[81] = {0}; //буфер на 80 символов + 1 для '\0'
	char *res = NULL;
	int len = 0; // текущая длина строки
	int n = 0;// кол-во считанных символов

	printf(prompt);
	
	do
	{
		n = scanf("%80[^\n]", buf);
		printf("debug: %d\n", n);
		if (n < 0)
		{
			if (!res){
				return NULL;
			}
		}
		else if (n > 0)
		{
			
			int ch_len = stringLen(buf);
			int str_len = len + ch_len;
			res = realloc(res, str_len + 1);
			my_memcpy(res + len, buf, ch_len);
			len = str_len;

			if (res == NULL)
			{
				printf("ошибка выделения памяти\n");
				return NULL;
			}
		}
		else
		{
			scanf("%*c");
		}
	}while (n > 0);

	if (len > 0)
	{
		res[len] = '\0';
	}
	else
	{
		res = calloc(1, sizeof(char));

		if (res == NULL)
		{
			printf("ошибка выделения памяти\n");
			return NULL;
		}	
	}

	return res;
}

char *strCpy(const char *str) //strdup
{
	char *res = malloc(stringLen(str) + 1);

	if (res == NULL)
	{
		printf("ошибка выделения памяти\n");
		return NULL;
	}

	my_memcpy (res,str, stringLen(str) + 1);
	return res;
}

char *my_strrchr(const char *str, const char ch)
{
	const char *last_symb = NULL;

	while (*str != '\0')
	{
		if (*str == ch)
		{
			last_symb = str;
		}
		str++;
	}

	return (char *)last_symb;
}

char *my_strchr(const char *str, const char ch)
{
	while ((*str) && (*str != ch))
	{
		str++;
	}

	if (*str)
	{
		return (char *)str;
	}
	else
	{
		return NULL;
	}
}

char *my_strtok(char *str, const char *del)
{
	static char *next;

	if (str != NULL)
	{
		next = str;
		while ((*next) && (my_strchr(del, *next)))
		{
			*next = '\0';
			next++;
		}
	}

	if (*next == '\0')
	{
		return NULL;
	}

	str = next;
	while ((*next) && (!my_strchr(del, *next)))
	{
		next++;
	}

	while ((*next) && (my_strchr(del, *next)))
	{
		*next = '\0';
		next++;
	}
	return str;
}
