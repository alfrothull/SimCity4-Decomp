#include "cS3DVector3.h"

struct N;
struct N { N *next; unsigned key; cS3DVector3 *pb; cS3DVector3 *pe; };
#define ADV(n, key) { N *nx = (n)->next; if (nx) (n) = nx; else { unsigned i = (key) % (unsigned)(t->e - t->b); unsigned cnt = t->e - t->b; (n) = 0; do { i++; if (i >= cnt) break; (n) = t->b[i]; } while (!(n)); } }
//@@block 0053EC40
#include <vector>
#include <hash_map>
typedef std::hash_map<unsigned long, std::vector<cS3DVector3> > M_EC40_0053EC40;
struct C_EC40_0053EC40 { char pad_0xad[0x1c]; M_EC40_0053EC40 m; void OffsetBy(cS3DVector3 d); };
#pragma code_seg(".text$0053EC40")
void C_EC40_0053EC40::OffsetBy(cS3DVector3 d)
{
    M_EC40_0053EC40::iterator it; for (it = m.begin(); it != m.end(); ++it)
    {
        for (std::vector<cS3DVector3>::iterator p = (*it).second.begin(); p != (*it).second.end(); ++p)
        {
            p->x = d.x + p->x;
            p->y = d.y + p->y;
            p->z = d.z + p->z;
        }
    }
}
#pragma code_seg()






