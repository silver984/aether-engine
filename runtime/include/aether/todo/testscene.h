#pragma once

#include <aether/scene.h>

class testscene : public aether::scene {
 public:
  using aether::scene::scene;

 protected:
  bool init_() override;
};