/*
 * Minimal Sundials CVODE Example (Compatible with Sundials v7.0+)
 * Solves: dy/dt = -0.5 * y, y(0) = 1.0
 */

#include <cmath>
#include <cstdio> // For printf
#include <iostream>
#include <vector>

// Sundials includes
#include <cvode/cvode.h>               // Prototype for CVODE
#include <nvector/nvector_serial.h>    // Serial N_Vector
#include <sundials/sundials_context.h> // Context (Required for v6+)
#include <sundials/sundials_types.h>   // Defs of sunrealtype, sunindextype
#include <sunlinsol/sunlinsol_dense.h> // Access to dense SUNLinearSolver
#include <sunmatrix/sunmatrix_dense.h> // Access to dense SUNMatrix

// User-supplied function called by the solver
// f(t,y) = -0.5 * y
static int f(sunrealtype t, N_Vector y, N_Vector ydot, void *user_data)
{
    sunrealtype *y_data = N_VGetArrayPointer(y);
    sunrealtype *ydot_data = N_VGetArrayPointer(ydot);

    ydot_data[0] = -0.5 * y_data[0];

    return 0; // Return 0 indicates success
}

int main()
{
    std::cout << "--- Minimal Sundials CVODE Example (v7+) ---" << std::endl;

    // 0. Create the SUNDIALS context (Mandatory in v6+)
    SUNContext ctx;
    if (SUNContext_Create(NULL, &ctx) != 0)
    {
        std::cerr << "Error creating SUNContext" << std::endl;
        return 1;
    }

    // 1. Initialize variables
    sunrealtype t0 = 0.0;
    sunrealtype reltol = 1e-4;
    sunrealtype abstol = 1e-8;
    sunindextype N = 1; // Problem dimension

    // 2. Create the solution vector y and set initial condition y(0) = 1.0
    N_Vector y = N_VNew_Serial(N, ctx);
    if (y == NULL)
        return 1;
    NV_Ith_S(y, 0) = 1.0;

    // 3. Create the CVODE memory block
    // CV_ADAMS is appropriate for non-stiff problems
    void *cvode_mem = CVodeCreate(CV_ADAMS, ctx);
    if (cvode_mem == NULL)
        return 1;

    // 4. Initialize CVODE
    if (CVodeInit(cvode_mem, f, t0, y) != CV_SUCCESS)
        return 1;

    // 5. Set integration tolerances
    if (CVodeSStolerances(cvode_mem, reltol, abstol) != CV_SUCCESS)
        return 1;

    // 6. Create Dense Matrix and Linear Solver
    // Required because even non-stiff methods usually need a linear solver set up
    SUNMatrix A = SUNDenseMatrix(N, N, ctx);
    SUNLinearSolver LS = SUNLinSol_Dense(y, A, ctx);
    if (CVodeSetLinearSolver(cvode_mem, LS, A) != CV_SUCCESS)
        return 1;

    // 7. Integration loop
    sunrealtype t = 0.0;
    sunrealtype tout = 1.0;
    sunrealtype t_final = 10.0;

    std::cout << "Solving dy/dt = -0.5*y, y(0)=1.0" << std::endl;
    printf("   t        y         Exact      Error\n");
    printf("------------------------------------------\n");

    while (tout <= t_final)
    {
        int flag = CVode(cvode_mem, tout, y, &t, CV_NORMAL);

        if (flag < 0)
        {
            std::cerr << "CVode failed with flag: " << flag << std::endl;
            break;
        }

        sunrealtype y_val = NV_Ith_S(y, 0);
        sunrealtype exact = std::exp(-0.5 * t);

        printf("%5.2f   %8.5f   %8.5f   %8.2e\n", t, y_val, exact, std::abs(y_val - exact));

        if (flag == CV_SUCCESS)
        {
            tout += 1.0;
        }
    }

    // 8. Free memory
    N_VDestroy(y);
    CVodeFree(&cvode_mem);
    SUNLinSolFree(LS);
    SUNMatDestroy(A);
    SUNContext_Free(&ctx);

    std::cout << "--- Done ---" << std::endl;
    return 0;
}