// Minimal offline host: raw float32 channels in, raw float32 channels out.
// Usage: chain <sr> <in.raw> <out.raw> [name=value ...]   (interleaved samples)
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <string>
#include <vector>

#define FAUSTFLOAT float
struct Meta { void declare(const char*, const char*) {} };
struct UI {
    std::map<std::string, float*> zones;
    void openVerticalBox(const char*) {}
    void openHorizontalBox(const char*) {}
    void closeBox() {}
    void declare(float*, const char*, const char*) {}
    void addNumEntry(const char* l, float* z, float, float, float, float) { zones[l] = z; }
};
struct dsp { virtual ~dsp() {} };

#include "chain.hpp"

int main(int argc, char** argv) {
    if (argc < 4) return 2;
    static mydsp d;
    d.init(std::atoi(argv[1]));
    UI ui;
    d.buildUserInterface(&ui);
    for (int i = 4; i < argc; ++i) {
        std::string a = argv[i];
        auto eq = a.find('=');
        auto z = ui.zones.find(a.substr(0, eq));
        if (eq == std::string::npos || z == ui.zones.end()) {
            std::fprintf(stderr, "unknown setting %s\n", argv[i]);
            return 2;
        }
        *z->second = std::stof(a.substr(eq + 1));
    }
    const int ni = d.getNumInputs(), no = d.getNumOutputs(), block = 512;
    FILE* in = std::fopen(argv[2], "rb");
    FILE* out = std::fopen(argv[3], "wb");
    if (!in || !out) return 1;
    std::vector<float> ib(ni * block), ob(no * block);
    std::vector<std::vector<float>> ic(ni, std::vector<float>(block)), oc(no, std::vector<float>(block));
    std::vector<float*> ip, op;
    for (auto& c : ic) ip.push_back(c.data());
    for (auto& c : oc) op.push_back(c.data());
    size_t got;
    while ((got = std::fread(ib.data(), sizeof(float) * ni, block, in)) > 0) {
        for (size_t s = 0; s < got; ++s)
            for (int c = 0; c < ni; ++c) ic[c][s] = ib[s * ni + c];
        d.compute((int)got, ip.data(), op.data());
        for (size_t s = 0; s < got; ++s)
            for (int c = 0; c < no; ++c) ob[s * no + c] = oc[c][s];
        std::fwrite(ob.data(), sizeof(float) * no, got, out);
    }
    std::fclose(in);
    std::fclose(out);
}
