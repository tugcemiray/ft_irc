#include "Channel.hpp"

Channel::Channel()
    : _name(""), _topic(""), _inviteOnly(false), _topicRestricted(false), _key(""), _limit(0) {}

Channel::Channel(const std::string &name)
    : _name(name), _topic(""), _inviteOnly(false), _topicRestricted(false), _key(""), _limit(0) {}

Channel::Channel(const Channel &other)
    : _name(other._name),
      _topic(other._topic),
      _members(other._members),
      _operators(other._operators),
      _inviteOnly(other._inviteOnly),
      _topicRestricted(other._topicRestricted),
      _key(other._key),
      _limit(other._limit),
      _invited(other._invited) {}

Channel &Channel::operator=(const Channel &other) {
    if (this != &other) {
        _name = other._name;
        _topic = other._topic;
        _members = other._members;
        _operators = other._operators;
        _inviteOnly = other._inviteOnly;
        _topicRestricted = other._topicRestricted;
        _key = other._key;
        _limit = other._limit;
        _invited = other._invited;
    }
    return *this;
}

Channel::~Channel() {}

// --- üyeler ---
void Channel::addMember(int fd) { _members.insert(fd); }
void Channel::removeMember(int fd) {
    _members.erase(fd);
    _operators.erase(fd);
    _invited.erase(fd);
}
bool Channel::isMember(int fd) const { return _members.find(fd) != _members.end(); }

// --- operatörler ---
void Channel::addOperator(int fd) { _operators.insert(fd); }
void Channel::removeOperator(int fd) { _operators.erase(fd); }
bool Channel::isOperator(int fd) const { return _operators.find(fd) != _operators.end(); }

// --- temel bilgiler ---
const std::string& Channel::getName() const { return _name; }
const std::string& Channel::getTopic() const { return _topic; }
void Channel::setTopic(const std::string& topic) { _topic = topic; }
const std::set<int>& Channel::getMembers() const { return _members; }

// --- modlar ---
bool Channel::isInviteOnly() const { return _inviteOnly; }
void Channel::setInviteOnly(bool v) { _inviteOnly = v; }
bool Channel::isTopicRestricted() const { return _topicRestricted; }
void Channel::setTopicRestricted(bool v) { _topicRestricted = v; }
const std::string& Channel::getKey() const { return _key; }
void Channel::setKey(const std::string& k) { _key = k; }
size_t Channel::getLimit() const { return _limit; }
void Channel::setLimit(size_t l) { _limit = l; }

// --- davetler ---
void Channel::addInvite(int fd) { _invited.insert(fd); }
bool Channel::isInvited(int fd) const { return _invited.find(fd) != _invited.end(); }
void Channel::removeInvite(int fd) { _invited.erase(fd); }