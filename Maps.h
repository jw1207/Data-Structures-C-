#ifndef MAPS_H_INCLUDED
#define MAPS_H_INCLUDED

#include <map>
    /**
     * @class Maps
     * @brief  Template-based wrapper class for std::map providing simplified access and iteration.
     *
     * The Maps class encapsulates a standard C++ std::map container and provides
     * a simplified interface for insertion, lookup, and iteration. It serves as a
     * higher-level abstraction of the STL map to align with the project’s data model
     * design while still providing efficient key-based lookup and automatic ordering
     * of keys.
     *
     * @tparam K The key type used to uniquely identify elements in the map.
     * @tparam V The value type associated with each key.
     *
     * @note Keys in the map are automatically ordered based on their overloaded
     *       comparison operators (operator<). Ensure that the key type K defines
     *       proper comparison logic.
     *
     * @bug No known bugs.
     * @see std::map
     * @author Justin
     * @version 01
     * @date 11/11/2025 Justin, Created and documented
     */

template <typename K, typename V>
class Maps
{
public:
    /**
     * @typedef const_iterator
     * @brief  Defines a constant iterator type for read-only traversal of map elements.
     *
     * This iterator provides access to key–value pairs (`std::pair<const K, V>`)
     * without allowing modification of keys or values. It is primarily used in
     * range-based or manual iteration loops.
     */
    typedef typename std::map<K,V>::const_iterator const_iterator;
    /**
     * @brief  Inserts a new key–value pair into the map.
     *
     * If the key already exists, the existing value will be overwritten with
     * the new value provided.
     *
     * @param key   The key associated with the value.
     * @param value The value to insert or update.
     *
     * @pre  The key must support comparison using operator<.
     * @post If the key already exists, its value is replaced.
     */
    void Insert(const K& key, const V& value);
    /**
     * @brief  Checks if a given key exists within the map.
     *
     * This method performs a key lookup using std::map::find().
     *
     * @param key The key to search for.
     * @return True if the key exists, false otherwise.
     *
     * @pre  The key must be comparable using operator<.
     * @post Does not modify the map.
     */
    bool Contains(const K& key) const;
    /**
     * @brief  Returns a constant iterator pointing to the first element in the map.
     *
     * Useful for initiating manual iteration over the map’s contents.
     *
     * @return Constant iterator to the beginning of the map.
     */
    typename std::map<K,V>::const_iterator start() const;
    /**
     * @brief  Returns a constant iterator pointing past the last element in the map.
     *
     * Typically used as the end condition for iteration loops.
     *
     * @return Constant iterator to one past the last element in the map.
     */
    typename std::map<K,V>::const_iterator finish() const;

private:
    /**
     * @brief Internal std::map container that holds the key–value pairs.
     *
     * Keys are automatically sorted according to their comparison operators.
     */
    std::map<K,V> data;

};
// Returns a constant iterator pointing to the first element in the map.
// This is used to begin iterating through the map's key–value pairs.
template<typename K, typename V>
typename std::map<K,V>:: const_iterator Maps<K,V>::start() const
{
    return data.begin();
}
// Returns a constant iterator pointing one past the last element in the map.
// Commonly used as the end condition for map iteration loops.
template<typename K, typename V>
typename std::map<K,V>:: const_iterator Maps<K,V>::finish() const
{
    return data.end();
}
// Inserts a key–value pair into the map.
// If the key already exists, the corresponding value is updated.
template<typename K, typename V>
void Maps<K,V>::Insert(const K& key, const V& value)
{
    data[key] = value;
}
// Checks if a specified key exists in the map.
// Returns true if the key is found, false otherwise.
template <typename K, typename V>
bool Maps<K,V>::Contains(const K& key) const
{
    typename std::map<K,V>::const_iterator itr = data.find(key);
    return itr != data.end();
}
#endif // MAPS_H_INCLUDED
