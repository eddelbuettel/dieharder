/*
 *========================================================================
 * $Id: dieharder.h 529 2011-04-01 17:49:31Z rgbatduke $
 *
 * See copyright in copyright.h and the accompanying file COPYING
 *========================================================================
 */

#include "copyright.h"

/* To enable large file support */
#define _FILE_OFFSET_BITS 64

#include <dieharder/libdieharder.h>

/*
 * Flags and variables to control all output formatting etc.  tflag_default
 * is set in set_globals to a default to be used if -T 0 is selected.
 * tflag is otherwise accumulated from a series of -T FLAG calls, where
 * flag can be either numerical or a field/control name.  table_separator
 * allows a user to pick their favorite field separator in the final output
 * table: a blank is easy to parse, a | is easy to read, a , is easy to
 * import into a spreadsheet (after filtering away e.g. # lines).  We make
 * blank the default because it is hard to specify a blank on the CL but
 * easy to specify the others?
 */
extern unsigned int tflag,tflag_default;
extern char table_separator;
#include "output.h"

/*
 * Variables to handle test selection.  parsecl can EITHER be fed a
 * test number OR a test name; we have to sort that out when we
 * choose a test.
 */
extern int dtest_num;
extern char dtest_name[128];
extern char generator_name[128];

/*
 * user_template sources are here, not in library
 */
#include "user_template.h"

extern double rng_avg_time_nsec,rng_rands_per_second;
extern double strategy;

#ifdef RDIEHARDER
 Test **rdh_testptr;		/* kludge: need a global to report back to R */
 Dtest *rdh_dtestptr;		/* kludge: need a global to report back to R */
#endif

 void list_rngs(void);
 void list_tests(void);
 void output_rnds(void);
 void Exit(int);
 void time_rng(void);
 void set_globals(void);
 void choose_rng(void);
 int execute_test(int);
 void run_all_tests(void);
 void run_test(void);
 void add_ui_rngs(void);
 void parsecl(int argc, char **argv);
 void output(Dtest *dtest,Test **test);
 void show_test_header(Dtest *dtest,Test **test);
 void show_test_header_debug(Dtest *dtest,Test **test);
 void test_header(Dtest *dtest);
 void show_test_results(Dtest *dtest,Test **test);
 void show_test_results_debut(Dtest *dtest,Test **test);
 void test_footer(Dtest *dtest, double pvalue, double *pvalues);

/*
 * List new rng types to be added in startup.c.  Use "empty" or
 * libdieharder rng sources as template, uncomment/clone the lines that
 * add your own type(s) in startup.c.  Consider sending "good" generators
 * that pass all or most tests or "classic" generators good or bad that
 * people might want to test back to me to include in libdieharder.
 */
 GSL_VAR const gsl_rng_type *gsl_rng_empty_random;


