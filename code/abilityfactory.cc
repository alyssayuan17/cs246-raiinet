export module abilityfactory;

import <memory>;

import ability;

// AbilityFactory: Creates Ability objects from their letter code.
export class AbilityFactory {
  public:
    AbilityFactory() = default;

    std::unique_ptr<Ability> create(char code) const;
};
