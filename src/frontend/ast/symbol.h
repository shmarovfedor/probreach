//
// Created by fedor on 29/09/2026.
//

#ifndef PROBREACH_SYMBOL_H
#define PROBREACH_SYMBOL_H

#include <string>
#include <ostream>
#include <memory>

class symbolt
{
private:
  const std::string value;

public:
  symbolt(const symbolt &symbol) : value(symbol.get_value())
  {
  }

  symbolt(const std::string value) : value(value)
  {
  }

  virtual ~symbolt() = default;

  bool operator==(const symbolt &other) const
  {
    return value == other.value;
  }

  bool operator<(const symbolt& other) const
  {
    return value < other.value;
  }

  virtual std::unique_ptr<symbolt> clone() const
  {
    return std::make_unique<symbolt>(*this);
  }

  virtual const std::string get_type() const
  {
    return "symbolt";
  }

  const std::string &get_value() const
  {
    return value;
  }

  virtual void print(std::ostream &out) const
  {
    out << value;
  }
  
  friend std::ostream &operator<<(std::ostream &os, const symbolt &e)
  {
    e.print(os);
    return os;
  }
};
#endif // PROBREACH_SYMBOL_H
