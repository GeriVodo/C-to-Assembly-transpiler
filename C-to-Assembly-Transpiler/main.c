#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

void main_cases(char *source) {
char c1, c2, c3;
int num;

	if (sscanf(source, "%c = %c & %d", &c1, &c2, &num) == 3) {
		printf("AND e%cx, %d\n", c1, num);
	} else if (sscanf(source, "%c = %c ^ %d", &c1, &c2, &num) == 3) {
		printf("XOR e%cx, %d\n", c1, num);
	} else if (sscanf(source, "%c = %d", &c1, &num) == 2) {
		printf("MOV e%cx, %d\n", c1, num);
	} else if (sscanf(source, "%c = %c ^ %c", &c1, &c2, &c3) == 3) {
		printf("XOR e%cx, e%cx\n", c1, c3);
	} else if (sscanf(source, "%c = %c & %c", &c1, &c2, &c3) == 3) {
		printf("AND e%cx, e%cx\n", c1, c3);
	} else if (sscanf(source, "%c = %c | %d", &c1, &c2, &num) == 3) {
		printf("OR e%cx, %d\n", c1, num);
	} else if (sscanf(source, "%c = %c + %d;", &c1, &c2, &num) == 3) {
		printf("ADD e%cx, %d\n", c1, num);
	} else if (sscanf(source, "%c = %c + %c;", &c1, &c2, &c3) == 3) {
		printf("ADD e%cx, e%cx\n", c1, c3);
	} else if (sscanf(source, "%c = %c - %d;", &c1, &c2, &num) == 3) {
		printf("SUB e%cx, %d\n", c1, num);
	} else if (sscanf(source, "%c = %c - %c;", &c1, &c2, &c3) == 3) {
		printf("SUB e%cx, e%cx\n", c1, c3);
	} else if (sscanf(source, "%c = %c * %d;", &c1, &c2, &num) == 3) {
		if (c1 == 'a') {
			printf("MUL %d\n", num);
		} else {
			printf("MOV eax, e%cx\n", c2);
			printf("MUL %d\n", num);
			printf("MOV e%cx, eax\n", c1);
		}
	} else if (sscanf(source, "%c = %c * %c;", &c1, &c2, &c3) == 3) {
		printf("MOV eax, e%cx\n", c2);
		printf("MUL e%cx\n", c3);
		printf("MOV e%cx, eax\n", c1);
	} else if (sscanf(source, "%c = %c / %d;", &c1, &c2, &num) == 3) {
		if (num != 0) {
			printf("MOV eax, e%cx\n", c2);
			printf("DIV %d\n", num);
			printf("MOV e%cx, eax\n", c1);
		} else {
			printf("Error\n");
		}
	} else if (sscanf(source, "%c = %c / %c;", &c1, &c2, &c3) == 3) {
		printf("MOV eax, e%cx\n", c2);
		printf("DIV e%cx\n", c3);
		printf("MOV e%cx, eax\n", c1);
	} else if (sscanf(source, "%c = %c >> %d;", &c1, &c2, &num) == 3) {
		printf("SHR e%cx, %d\n", c1, num);
	} else if (sscanf(source, "%c = %c << %d;", &c1, &c2, &num) == 3) {
		printf("SHL e%cx, %d\n", c1, num);
	} else if (sscanf(source, "%c = %c | %c", &c1, &c2, &c3) == 3) {
		if (c2 == c3)
			printf("OR e%cx, e%cx\n", c1, c3);
		else
			printf("OR e%cx, e%cx\n", c1, c3);
	} else if (sscanf(source, "%c = %c", &c1, &c2) == 2) {
		printf("MOV e%cx, e%cx\n", c1, c2);
	}
}

void if_case(char **lines, int *i, int total_lines) {
	char c1, sign[3];
	int num;

	if (sscanf(lines[*i], "if (%c %2s %d)", &c1, sign, &num) == 3) {
		printf("CMP e%cx, %d\n", c1, num);
		if (strcmp(sign, "<") == 0)
			printf("JGE end_label\n");
		else if (strcmp(sign, "<=") == 0)
			printf("JG end_label\n");
		else if (strcmp(sign, ">") == 0)
			printf("JLE end_label\n");
		else if (strcmp(sign, ">=") == 0)
			printf("JL end_label\n");
		else if (strcmp(sign, "==") == 0)
			printf("JNE end_label\n");
	}

	(*i)++;

	if (*i < total_lines && strcmp(lines[*i], "{") == 0)
		(*i)++;
	while (*i < total_lines) {
		char *line = lines[*i];

		while (*line && isspace(*line))
			line++;

		if (strcmp(line, "}") == 0)
			break;
		if (strlen(line) == 0) {
			(*i)++;
			continue;
		}

		main_cases(line);
		(*i)++;
	}

	printf("end_label:\n");
}

void while_case(char **lines, int *i, int total_lines) {
	char c1, sign[3];
	int num;

	if (sscanf(lines[*i], "while (%c %2s %d)", &c1, sign, &num) == 3) {
		printf("start_loop:\n");
		printf("CMP e%cx, %d\n", c1, num);
		if (strcmp(sign, "<") == 0)
			printf("JGE end_label\n");
		else if (strcmp(sign, "<=") == 0)
			printf("JG end_label\n");
		else if (strcmp(sign, ">") == 0)
			printf("JLE end_label\n");
		else if (strcmp(sign, ">=") == 0)
			printf("JL end_label\n");
		else if (strcmp(sign, "==") == 0)
			printf("JNE end_label\n");
	}

	(*i)++;
	if (*i < total_lines && strcmp(lines[*i], "{") == 0)
		(*i)++;
	while (*i < total_lines) {
		char *line = lines[*i];

		while (*line && isspace(*line))
			line++;

	if (strcmp(line, "}") == 0)
		break;
	if (strlen(line) == 0) {
		(*i)++;
		continue;
	}
		main_cases(line);
		(*i)++;
	}
	printf("JMP start_loop\n");
	printf("end_label:\n");
}

void for_case(char **lines, int *i, int total_lines) {
char c1;
char c2;
char c3;
int num1;
int num2;
int num3;
char sign[3];

if (sscanf(lines[*i], "for (%c = %d; %c %2s %d; %c = %c + %d)", &c1, &num1, &c2, sign, &num2, &c3, &c3, &num3) >= 6) {
	printf("MOV e%cx, %d\n", c1, num1);
	printf("start_loop:\n");
	printf("CMP e%cx, %d\n", c2, num2);

	if (strcmp(sign, "<") == 0)
		printf("JGE end_label\n");
	else if (strcmp(sign, "<=") == 0)
		printf("JG end_label\n");
	else if (strcmp(sign, ">") == 0)
		printf("JLE end_label\n");
	else if (strcmp(sign, ">=") == 0)
		printf("JL end_label\n");
	else if (strcmp(sign, "==") == 0)
		printf("JNE end_label\n");
	}

	(*i)++;
	if (*i < total_lines && strcmp(lines[*i], "{") == 0)
		(*i)++;

	while (*i < total_lines) {
		char *line = lines[*i];

		while (*line && isspace(*line))
			line++;

		if (strcmp(line, "}") == 0)
			break;
		if (strlen(line) == 0) {
			(*i)++;
			continue;
		}
		main_cases(line);
		(*i)++;
	}

	printf("ADD e%cx, %d\n", c3, num3);
	printf("JMP start_loop\n");
	printf("end_loop:\n");
}

int main(void) {
	char *lines[1000];
	int line_count = 0;
	char buffer[256];

	while (fgets(buffer, sizeof(buffer), stdin)) {
		buffer[strcspn(buffer, "\n")] = '\0';
		if (strlen(buffer) == 0)
			continue;

		lines[line_count] = malloc(strlen(buffer) + 1);
		strcpy(lines[line_count], buffer);
		line_count++;
	}

	int i = 0;
	while (i < line_count) {
		char *line = lines[i];
		while (*line && isspace(*line))
			line++;

		if (strncmp(line, "for (", 5) == 0) {
			for_case(lines, &i, line_count);
			while (i < line_count && strcmp(lines[i], "}") != 0)
				i++;
			if (i < line_count)
				i++;
		} else if (strncmp(line, "while (", 7) == 0) {
			while_case(lines, &i, line_count);
			while (i < line_count && strcmp(lines[i], "}") != 0)
				i++;
			if (i < line_count)
				i++;
		} else if (strncmp(line, "if (", 4) == 0) {
			if_case(lines, &i, line_count);
			while (i < line_count && strcmp(lines[i], "}") != 0)
				i++;
			if (i < line_count)
				i++;
		} else {
			main_cases(line);
			i++;
		}
	}

	for (int j = 0; j < line_count; j++)
		free(lines[j]);
	return 0;
}