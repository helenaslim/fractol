#include <stdio.h>

typedef struct s_complex
{
    double real; // x
    double i; //y
}t_complex;

// int main ()
// {
//     t_complex   z; //point
//     t_complex   c;
//     double      tmp_real;
    
//     z.real = 0; // x
//     z.i = 0; // y
    
//     c.real = 0.25;
//     c.i = 0.4;

//     for (int i = 0; i < 42; ++i)
//     {
//         // general formula 
//         // z = z^2 + c;

//         tmp_real = (z.real * z.real) - (z.i * z.i); // basically newx = x^2 - y^2

//         z.i = 2 *z.real * z.i; // new y
//         z.real = tmp_real; // now z = (x^2 - y^2, 2xy) z^2

//         // adding the c value // z = (X^2 - y^2 + 5, 2xy + 2) // z = z^2 +c.
//         z.real += c.real; 
//         z.i += c.i;
//         printf("iteration n-> %d real %f imaginary %f\n", i, z.real, z.i);
//     } 
// }
