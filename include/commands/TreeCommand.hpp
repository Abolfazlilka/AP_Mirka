#pragma once
#include <memory>
#include <ostream>

#include "Command.hpp"
#include "filesystem/Directory.hpp"

class TreeCommand : public Command {
public:
    void execute(const std::vector<std::string> &args, Context &context) override;
    std::string getDescription() const override;

private:
    void printTree(const std::shared_ptr<Directory> &directory,const std::string &prefix,std::ostream &out,Context &context) const;
};
