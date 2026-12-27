#include <cstdint>
#define START_NAMESPACE_DISTRHO
#define END_NAMESPACE_DISTRHO
#define override
#define d_version(...) 0
#define d_cconst(...) 0
enum { kParameterIsInteger=1,kParameterIsBoolean=2,kParameterIsOutput=4,kParameterIsAutomatable=8,kParameterIsTrigger=16 };
struct Parameter {const char* name,*symbol;int hints;struct {int max;}ranges;};
struct Plugin {Plugin(int,int,int){} double getSampleRate(){return 48000;}};
