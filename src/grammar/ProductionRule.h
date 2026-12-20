#pragma once

#include <string>
#include <utility>
#include <vector>

enum ProductionRuleType : uint8_t
{
    Choice,
    Concat,
};

/// `type` determines how the rule is interpreted.
/// "Choice" means `_name` ::= `_subs[0]` | `subs[1]` | ...
/// "Concat" means _`name` ::= `subs[0]` `subs[1]` ...
struct ProductionRuleSpec
{
    ProductionRuleType type;
    std::string symbolName;
    std::vector<std::string> subs;
};

/// "Complete" because you can define any grammar with a set of these without
/// having multiple rules with the same LHS. This is technically true for
/// `ProductionRule`, but only if you allow both `choice` and `concat` type
/// rules.
struct CompleteProductionRuleSpec
{
    std::string symbolName;
    std::vector<std::vector<std::string>> subs;
};
