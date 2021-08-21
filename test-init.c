#include <ghmm/ghmm.h>

#include "tssghmm.h"

int
main()
{
  /* Enable debug logging. */
  ghmm_set_loglevel(4);		/* LDEBUG */

  /* Initialize model. */
  ghmm_dmodel* model = NULL;
  model_tsshmm(&model);

  /* Print probability matrices. */
  fprintf(stdout, "Transition matrix: \n");
  ghmm_dmodel_A_print(stdout, model, "", " ", "\n");
  fprintf(stdout, "Emission matrix: \n");
  ghmm_dmodel_B_print(stdout, model, "", " ", "\n");

  /* Cleanup the model. */
  ghmm_dmodel_free(&model);

  return 0;
}
