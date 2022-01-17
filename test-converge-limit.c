/** @file

    @brief Does the model converge with extremely long generated sequences?
 */

#include <assert.h>
#include <stdlib.h>

#include <ghmm/reestimate.h>

#include "tssghmm.h"

int
main()
{
  /* Enable debug logging. */
  ghmm_set_loglevel(4);		/* LDEBUG */

  /* Initialize model. */
  ghmm_dmodel* expected = NULL;
  model_tsshmm(&expected);

  /* Copy model and completely randomize all parameters. */
  ghmm_dmodel* model = ghmm_dmodel_copy(expected);
  srand(12345);
  /* Offset transitions. */
  ghmm_dmodel_set_transition(model, 0, 0, 0.8);
  ghmm_dmodel_set_transition(model, 0, 1, 0.1);
  ghmm_dmodel_set_transition(model, 0, 4, 0.1);

  /* Print probability matrices before training. */
  fprintf(stdout, "\nBefore training:\n");
  ghmm_dmodel_print(stdout, model);
  /* Flush in case the next model sanity test or sequence malloc fails. */
  fflush(stdout);

  /* Sanity check randomized parameters. */
  assert(ghmm_dmodel_check(model) == 0);

  /* Verify the changed model trained on data from the true model
     converges to the true parameters. */
  ghmm_dseq* seq =
    /* Surprisingly, the global_len of 33.5e6 int works but going just one
       higher to 33.6e6 always fails with SIGSEGV.  Changing seq_number allows
       exceeding the 33.5e6 global_len limit.  INT_MAX is 2.1 billion so not
       sure why 34 million fails.  Similarly, seq_number also throws SIGSEGV
       with 1.6e6 but works fine with 1.5e6. */
    ghmm_dmodel_generate_sequences(expected, 12345, 10, 1.5e6, 1);
  int converged = ghmm_dmodel_baum_welch(model, seq);
  ghmm_dseq_free(&seq);

  /* Print probability matrices after training. */
  fprintf(stdout, "\nAfter training:\n");
  ghmm_dmodel_print(stdout, model);

  /* Compare transition matrices. */
  double diff_max[2] = {0.0, 0.0};
  ghmm_dmodel* models[2] = {model, expected};
  print_and_compare(diff_max, models);
  /* Flush in case the next convergence assertion fails. */
  fflush(stdout);

  /* Should converge. */
  assert(converged == 0);

  /* Cleanup models. */
  ghmm_dmodel_free(&model);
  ghmm_dmodel_free(&expected);

  return 0;
}
