#include <aether/runtime.h>

#include <fstream>

namespace aether {

void runtime_launch() {
  std::ofstream f;
  f.open("runtime launched");
  if (f.is_open()) {
    f.close();
  }
}

} // namespace aether