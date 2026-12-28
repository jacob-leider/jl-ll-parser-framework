#pragma once

#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

// TODO: We want a production rule to be able to choose between a variant and a
// vector of variants. Solution: One class, multiple constructors.

/// IR = "internal representation"
///
/// This is a simpler representation to reason about algorithmically. `type`
/// determines how the rule is interpreted.
///
/// * `Altern` means `_name` ::= `_subs[0]` | `subs[1]` | ...
///
/// * `Concat` means `_name` ::= `subs[0]` `subs[1]` ...
///
/// Note that these are strictly weaker than `ProductionRule`s in the sense that
/// a `ProductionRuleIR` can be represented by a `ProductionRule`, but a
/// `ProductionRule` cannot always be represented by a `ProductionRuleIR`.
class ProductionRuleIR
{
  public:
    ProductionRuleIR(std::string symbolName, std::vector<std::string> rhs,
                     bool isConcat = true);

    ProductionRuleIR(ProductionRuleIR &&) = default;
    ProductionRuleIR(const ProductionRuleIR &) = default;
    ProductionRuleIR &operator=(ProductionRuleIR &&) = default;
    ProductionRuleIR &operator=(const ProductionRuleIR &) = default;
    ~ProductionRuleIR() = default;

    [[nodiscard]] bool IsConcat() const { return _isConcat; }
    [[nodiscard]] bool IsAltern() const { return !_isConcat; }

  private:
    bool _isConcat;
    std::string _symbolName;
    std::vector<std::string> _rhs;
};

struct ProductionRule
{
    std::string lhs;
    std::vector<std::string> rhs;

    void Validate() const;

    operator std::string() const;
};

/// Helper for IndexProductionRules
std::unordered_map<std::string, std::vector<std::vector<std::string>>>
BuildRuleMap(const std::vector<ProductionRule> &rules);

void ValidateProductionRule(const std::string &lhs,
                            const std::vector<std::string> &rhs);
