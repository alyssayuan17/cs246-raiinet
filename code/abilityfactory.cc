export module abilityfactory;

import <memory>;

import ability;

// AbilityFactory: Creates Ability objects from their letter code.
//
// Note: We intentionally avoid a std::map<std::function<...>> registry here.
// GCC 13 has known internal compiler errors with some combinations of
// modules + lambdas + comdat emission. A simple switch keeps the build
// stable on the Waterloo toolchain.
export class AbilityFactory {
  public:
    AbilityFactory() = default;

    std::unique_ptr<Ability> create(char code) const;
};
