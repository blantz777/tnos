#ifndef _SQL_H
#define _SQL_H

#ifdef SQL
#include <msql.h>

#define NULLSQLRESULT ((m_result *)0)


int dosql __ARGS((int argc, char *argv[], void *p));
void sql_init __ARGS((void));
int sql_open __ARGS((char *dbname));
void sql_error __ARGS((void));
void sql_close __ARGS((int sock));
void sql_endquery __ARGS((m_result *result));
m_result *sql_run __ARGS((int sock, char *query));
void sql_printheader __ARGS((m_result *result));
void sql_printresults __ARGS((m_result *result));
int sql_query __ARGS((char *query));


#endif /* SQL */

#endif /* _SQL_H */
