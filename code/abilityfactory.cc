export module abilityfactory;

import ability;

import <functional>;
import <map>;
import <memory>;

// AbilityFactory: Registry mapping ability letters to builders for each Ability subclass.
// Placeholder class; interface to be filled in from uml.pdf.
export class AbilityFactory {
  public:
    AbilityFactory();
    
    std::unique_ptr<Ability> create(char code) const;
  
  private:
    using Builder = std::function<std::unique_ptr<Ability>()>;
    std::map<char, Builder> registry;
};
