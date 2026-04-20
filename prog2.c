#include<stdio.h>
#include<stdlib.h>
#include"mstr.h"

#include<time.h>

#define SEPAR " \t"
#define ENT "> "

char *delete(const char *str)
{
	char *tmp_str = strCpy(str);
	int tmp_len = stringLen(tmp_str);

	char *res_str = calloc(tmp_len + 1, sizeof(char));
	int res_len = 0;

	char *last_word = NULL;

	if (res_str == NULL)
	{
		printf("не удалось выделить память\n");
		free(tmp_str);
		free(res_str);

		return NULL;
	}

	char *last_sep = my_strrchr(str, ' ');
	if (last_sep == NULL)
	{
		return NULL;
	}

	last_word = (last_sep + 1);

	
	int last_len = stringLen(last_word);
	char *word = my_strtok(tmp_str, SEPAR);

	while (word != NULL)
	{
		int w_len = stringLen(word);
		if (w_len <= last_len)
		{
			my_memcpy(res_str + res_len, word, w_len);
			res_len += w_len;
			res_str[res_len] = ' ';
			res_len++;
		}
		word = my_strtok(NULL, SEPAR);
	}

	free(tmp_str);

	if (res_len > 0)
	{
		res_len--;
	}

	res_str[res_len] = '\0';
	res_str = realloc(res_str, (res_len + 1) * sizeof(char));

	if (res_str == NULL)
	{
		printf("не удалось выделить память\n");
		return NULL;
	}
	return res_str;
}

int main()
{
	char *inp = entStr(ENT);
	while (inp != NULL)
	{
		printf("Начало: \"%s\"\n", inp);
		//clock_t start = clock();
		char *res = delete(inp);
		//clock_t end = clock();
		//float time = (float)(end - start) / CLOCKS_PER_SEC;
		printf("Результат: \"%s\"\n", res);
		//"Время: %f\n", time);
		free(inp);
		free(res);
		inp = entStr(ENT);
	}
	free(inp);
	return 0;
}
