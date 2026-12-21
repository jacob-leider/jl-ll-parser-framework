#pragma once

#include <string>
#include <utility>
#include <vector>

using ProductionRuleRHSVariant = std::vector<std::string>;
using ProductionRuleRHS = std::vector<ProductionRuleRHSVariant>;

// TODO: We want a production rule to be able to choose between a variant and a
// vector of variants. Solution: One class, multiple constructors.

/// `type` determines how the rule is interpreted.
/// "Choice" means `_name` ::= `_subs[0]` | `subs[1]` | ...
/// "Concat" means _`name` ::= `subs[0]` `subs[1]` ...
class ProductionRule
{
  public:
    ProductionRule(std::string symbolName, ProductionRuleRHS rhs)
        : _symbolName(std::move(symbolName)), _rhs(std::move(rhs))
    {
    }

    ProductionRule(std::string symbolName, ProductionRuleRHSVariant rhs)
        : _symbolName(std::move(symbolName)), _rhs({std::move(rhs)})
    {
    }

    ProductionRule(ProductionRule &&) = default;
    ProductionRule(const ProductionRule &) = default;
    ProductionRule &operator=(ProductionRule &&) = default;
    ProductionRule &operator=(const ProductionRule &) = default;
    ~ProductionRule() = default;

    [[nodiscard]] std::string SymbolName() const { return _symbolName; }
    [[nodiscard]] const ProductionRuleRHS &RHS() const { return _rhs; }

    [[nodiscard]] bool IsConcatRule() const { return _rhs.size() == 1; }

  private:
    std::string _symbolName;
    ProductionRuleRHS _rhs;
};
