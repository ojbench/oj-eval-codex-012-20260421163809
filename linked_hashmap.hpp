/**
 * implement a container like std::linked_hashmap
 */
#ifndef SJTU_LINKEDHASHMAP_HPP
#define SJTU_LINKEDHASHMAP_HPP

// only for std::equal_to<T> and std::hash<T>
#include <functional>
#include <cstddef>
#include "utility.hpp"
#include "exceptions.hpp"

namespace sjtu {
    /**
     * In linked_hashmap, iteration ordering is differ from map,
     * which is the order in which keys were inserted into the map.
     * You should maintain a doubly-linked list running through all
     * of its entries to keep the correct iteration order.
     *
     * Note that insertion order is not affected if a key is re-inserted
     * into the map.
     */
    
template<
	class Key,
	class T,
	class Hash = std::hash<Key>, 
	class Equal = std::equal_to<Key>
> class linked_hashmap {
    struct Node; // forward declaration for iterators
public:
	/**
	 * the internal type of data.
	 * it should have a default constructor, a copy constructor.
	 * You can use sjtu::linked_hashmap as value_type by typedef.
	 */
	typedef pair<const Key, T> value_type;
 
	/**
	 * see BidirectionalIterator at CppReference for help.
	 *
	 * if there is anything wrong throw invalid_iterator.
	 *     like it = linked_hashmap.begin(); --it;
	 *       or it = linked_hashmap.end(); ++end();
	 */
	class const_iterator;
	class iterator {
	private:
		// owning container and current node pointer
		linked_hashmap *owner;
		struct Node *cur;
	public:
		friend class linked_hashmap;
		friend class const_iterator;
		// The following code is written for the C++ type_traits library.
		// Type traits is a C++ feature for describing certain properties of a type.
		// For instance, for an iterator, iterator::value_type is the type that the 
		// iterator points to. 
		// STL algorithms and containers may use these type_traits (e.g. the following 
		// typedef) to work properly. 
		// See these websites for more information:
		// https://en.cppreference.com/w/cpp/header/type_traits
		// About value_type: https://blog.csdn.net/u014299153/article/details/72419713
		// About iterator_category: https://en.cppreference.com/w/cpp/iterator
		using difference_type = std::ptrdiff_t;
		using value_type = typename linked_hashmap::value_type;
		using pointer = value_type*;
		using reference = value_type&;
		using iterator_category = std::bidirectional_iterator_tag;


		iterator() : owner(nullptr), cur(nullptr) {}
		iterator(linked_hashmap *own, struct Node *p) : owner(own), cur(p) {}
		iterator(const iterator &other) : owner(other.owner), cur(other.cur) {}
		/**
		 * TODO iter++
		 */
		iterator operator++(int) {
			iterator tmp(*this);
			if (owner == nullptr || cur == nullptr) throw invalid_iterator();
			cur = cur->next;
			return tmp;
		}
		/**
		 * TODO ++iter
		 */
		iterator & operator++() {
			if (owner == nullptr || cur == nullptr) throw invalid_iterator();
			cur = cur->next;
			return *this;
		}
		/**
		 * TODO iter--
		 */
		iterator operator--(int) {
			iterator tmp(*this);
			if (owner == nullptr) throw invalid_iterator();
			if (cur == nullptr) {
				// end() -- should go to tail if not empty
				if (owner->tail == nullptr) throw invalid_iterator();
				cur = owner->tail;
				return tmp;
			}
			if (cur->prev == nullptr) throw invalid_iterator();
			cur = cur->prev;
			return tmp;
		}
		/**
		 * TODO --iter
		 */
		iterator & operator--() {
			if (owner == nullptr) throw invalid_iterator();
			if (cur == nullptr) {
				if (owner->tail == nullptr) throw invalid_iterator();
				cur = owner->tail;
				return *this;
			}
			if (cur->prev == nullptr) throw invalid_iterator();
			cur = cur->prev;
			return *this;
		}
		/**
		 * a operator to check whether two iterators are same (pointing to the same memory).
		 */
		value_type & operator*() const {
			if (cur == nullptr) throw invalid_iterator();
			return cur->data;
		}
		bool operator==(const iterator &rhs) const {
			return owner == rhs.owner && cur == rhs.cur;
		}
		bool operator==(const const_iterator &rhs) const;
		/**
		 * some other operator for iterator.
		 */
		bool operator!=(const iterator &rhs) const { return !(*this == rhs); }
		bool operator!=(const const_iterator &rhs) const;

		/**
		 * for the support of it->first. 
		 * See <http://kelvinh.github.io/blog/2013/11/20/overloading-of-member-access-operator-dash-greater-than-symbol-in-cpp/> for help.
		 */
		value_type* operator->() const noexcept { return &cur->data; }
	};
 
	class const_iterator {
		// it should has similar member method as iterator.
		//  and it should be able to construct from an iterator.
		private:
			const linked_hashmap *owner;
			const struct Node *cur;
		public:
			friend class linked_hashmap;
			friend class iterator;
			using difference_type = std::ptrdiff_t;
			using value_type = typename linked_hashmap::value_type;
			using pointer = const value_type*;
			using reference = const value_type&;
			using iterator_category = std::bidirectional_iterator_tag;
			const_iterator() : owner(nullptr), cur(nullptr) {}
			const_iterator(const const_iterator &other) : owner(other.owner), cur(other.cur) {}
			const_iterator(const iterator &other) : owner(other.owner), cur(other.cur) {}
			const_iterator(const linked_hashmap *own, const struct Node *p) : owner(own), cur(p) {}
			const_iterator operator++(int) {
				const_iterator tmp(*this);
				if (owner == nullptr || cur == nullptr) throw invalid_iterator();
				cur = cur->next;
				return tmp;
			}
			const_iterator & operator++() {
				if (owner == nullptr || cur == nullptr) throw invalid_iterator();
				cur = cur->next;
				return *this;
			}
			const_iterator operator--(int) {
				const_iterator tmp(*this);
				if (owner == nullptr) throw invalid_iterator();
				if (cur == nullptr) {
					if (owner->tail == nullptr) throw invalid_iterator();
					cur = owner->tail;
					return tmp;
				}
				if (cur->prev == nullptr) throw invalid_iterator();
				cur = cur->prev;
				return tmp;
			}
			const_iterator & operator--() {
				if (owner == nullptr) throw invalid_iterator();
				if (cur == nullptr) {
					if (owner->tail == nullptr) throw invalid_iterator();
					cur = owner->tail;
					return *this;
				}
				if (cur->prev == nullptr) throw invalid_iterator();
				cur = cur->prev;
				return *this;
			}
			reference operator*() const { if (cur == nullptr) throw invalid_iterator(); return cur->data; }
			pointer operator->() const noexcept { return &cur->data; }
			bool operator==(const const_iterator &rhs) const { return owner == rhs.owner && cur == rhs.cur; }
			bool operator!=(const const_iterator &rhs) const { return !(*this == rhs); }
			bool operator==(const iterator &rhs) const { return owner == rhs.owner && cur == rhs.cur; }
			bool operator!=(const iterator &rhs) const { return !(*this == rhs); }
			// And other methods in iterator.
			// And other methods in iterator.
			// And other methods in iterator.
	};
 
	/**
	 * TODO two constructors
	 */
	linked_hashmap() : buckets(nullptr), bucket_count(0), sz(0), head(nullptr), tail(nullptr), hash_fn(Hash()), eq_fn(Equal()) {
		init_buckets(16);
	}
	linked_hashmap(const linked_hashmap &other) : buckets(nullptr), bucket_count(0), sz(0), head(nullptr), tail(nullptr), hash_fn(other.hash_fn), eq_fn(other.eq_fn) {
		init_buckets(other.bucket_count > 0 ? other.bucket_count : 16);
		// preserve insertion order
		for (Node *p = other.head; p != nullptr; p = p->next) {
			insert(p->data);
		}
	}
 
	/**
	 * TODO assignment operator
	 */
	linked_hashmap & operator=(const linked_hashmap &other) {
		if (this == &other) return *this;
		clear();
		delete[] buckets;
		buckets = nullptr;
		bucket_count = 0;
		hash_fn = other.hash_fn;
		eq_fn = other.eq_fn;
		init_buckets(other.bucket_count > 0 ? other.bucket_count : 16);
		for (Node *p = other.head; p != nullptr; p = p->next) insert(p->data);
		return *this;
	}
 
	/**
	 * TODO Destructors
	 */
	~linked_hashmap() {
		clear();
		if (buckets) delete[] buckets;
	}
 
	/**
	 * TODO
	 * access specified element with bounds checking
	 * Returns a reference to the mapped value of the element with key equivalent to key.
	 * If no such element exists, an exception of type `index_out_of_bound'
	 */
	T & at(const Key &key) {
		Node *p = find_node(key);
		if (!p) throw index_out_of_bound();
		return p->data.second;
	}
	const T & at(const Key &key) const {
		Node *p = const_cast<linked_hashmap*>(this)->find_node(key);
		if (!p) throw index_out_of_bound();
		return p->data.second;
	}
 
	/**
	 * TODO
	 * access specified element 
	 * Returns a reference to the value that is mapped to a key equivalent to key,
	 *   performing an insertion if such key does not already exist.
	 */
	T & operator[](const Key &key) {
		Node *p = find_node(key);
		if (p) return p->data.second;
		ensure_capacity();
		Node *n = new Node(key, T());
		append_node(n);
		link_bucket(n);
		++sz;
		return n->data.second;
	}
 
	/**
	 * behave like at() throw index_out_of_bound if such key does not exist.
	 */
	const T & operator[](const Key &key) const {
		Node *p = const_cast<linked_hashmap*>(this)->find_node(key);
		if (!p) throw index_out_of_bound();
		return p->data.second;
	}
 
	/**
	 * return a iterator to the beginning
	 */
	iterator begin() { return iterator(this, head); }
	const_iterator cbegin() const { return const_iterator(this, head); }
 
	/**
	 * return a iterator to the end
	 * in fact, it returns past-the-end.
	 */
	iterator end() { return iterator(this, nullptr); }
	const_iterator cend() const { return const_iterator(this, nullptr); }
 
	/**
	 * checks whether the container is empty
	 * return true if empty, otherwise false.
	 */
	bool empty() const { return sz == 0; }
 
	/**
	 * returns the number of elements.
	 */
	size_t size() const { return sz; }
 
	/**
	 * clears the contents
	 */
	void clear() {
		Node *p = head;
		while (p) {
			Node *nxt = p->next;
			delete p;
			p = nxt;
		}
		head = tail = nullptr;
		sz = 0;
		// reset buckets chains
		for (size_t i = 0; i < bucket_count; ++i) buckets[i] = nullptr;
	}
 
	/**
	 * insert an element.
	 * return a pair, the first of the pair is
	 *   the iterator to the new element (or the element that prevented the insertion), 
	 *   the second one is true if insert successfully, or false.
	 */
	pair<iterator, bool> insert(const value_type &value) {
		Node *exist = find_node(value.first);
		if (exist) return pair<iterator, bool>(iterator(this, exist), false);
		ensure_capacity();
		Node *n = new Node(value.first, value.second);
		append_node(n);
		link_bucket(n);
		++sz;
		return pair<iterator, bool>(iterator(this, n), true);
	}
 
	/**
	 * erase the element at pos.
	 *
	 * throw if pos pointed to a bad element (pos == this->end() || pos points an element out of this)
	 */
	void erase(iterator pos) {
		if (pos.owner != this || pos.cur == nullptr) throw invalid_iterator();
		Node *n = pos.cur;
		// unlink from list
		if (n->prev) n->prev->next = n->next; else head = n->next;
		if (n->next) n->next->prev = n->prev; else tail = n->prev;
		// unlink from bucket
		size_t idx = bucket_index(n->data.first);
		Node *p = buckets[idx];
		Node *prev = nullptr;
		while (p) {
			if (p == n) {
				if (prev) prev->hnext = p->hnext; else buckets[idx] = p->hnext;
				break;
			}
			prev = p; p = p->hnext;
		}
		delete n;
		--sz;
	}
 
	/**
	 * Returns the number of elements with key 
	 *   that compares equivalent to the specified argument,
	 *   which is either 1 or 0 
	 *     since this container does not allow duplicates.
	 */
	size_t count(const Key &key) const { return const_cast<linked_hashmap*>(this)->find_node(key) ? 1 : 0; }
 
	/**
	 * Finds an element with key equivalent to key.
	 * key value of the element to search for.
	 * Iterator to an element with key equivalent to key.
	 *   If no such element is found, past-the-end (see end()) iterator is returned.
	 */
	iterator find(const Key &key) { return iterator(this, find_node(key)); }
	const_iterator find(const Key &key) const { return const_iterator(this, const_cast<linked_hashmap*>(this)->find_node(key)); }

private:
	struct Node {
		value_type data;
		Node *prev;
		Node *next;
		Node *hnext;
		Node(const Key &k, const T &v) : data(k, v), prev(nullptr), next(nullptr), hnext(nullptr) {}
	};

	Node **buckets;
	size_t bucket_count;
	size_t sz;
	Node *head;
	Node *tail;
	Hash hash_fn;
	Equal eq_fn;

	void init_buckets(size_t n) {
		bucket_count = (n < 8 ? 8 : n);
		buckets = new Node*[bucket_count];
		for (size_t i = 0; i < bucket_count; ++i) buckets[i] = nullptr;
	}

	size_t bucket_index(const Key &k) const {
		return (size_t)(hash_fn(k)) % bucket_count;
	}

	Node *find_node(const Key &key) {
		size_t idx = bucket_index(key);
		Node *p = buckets[idx];
		while (p) {
			if (eq_fn(p->data.first, key)) return p;
			p = p->hnext;
		}
		return nullptr;
	}

	void append_node(Node *n) {
		if (tail == nullptr) { head = tail = n; }
		else { tail->next = n; n->prev = tail; tail = n; }
	}

	void link_bucket(Node *n) {
		size_t idx = bucket_index(n->data.first);
		n->hnext = buckets[idx];
		buckets[idx] = n;
	}

	void ensure_capacity() {
		if ((sz + 1) * 4 >= bucket_count * 3) rehash(bucket_count * 2);
	}

	void rehash(size_t new_count) {
		Node **nb = new Node*[new_count];
		for (size_t i = 0; i < new_count; ++i) nb[i] = nullptr;
		// rechain
		for (Node *p = head; p != nullptr; p = p->next) {
			size_t idx = (size_t)(hash_fn(p->data.first)) % new_count;
			p->hnext = nb[idx];
			nb[idx] = p;
		}
		delete[] buckets;
		buckets = nb;
		bucket_count = new_count;
	}

};

// Define cross-operators outside class with full template qualification
template<
    class Key,
    class T,
    class Hash,
    class Equal
>
inline bool linked_hashmap<Key,T,Hash,Equal>::iterator::operator==(const const_iterator &rhs) const {
    return owner == rhs.owner && cur == rhs.cur;
}

template<
    class Key,
    class T,
    class Hash,
    class Equal
>
inline bool linked_hashmap<Key,T,Hash,Equal>::iterator::operator!=(const const_iterator &rhs) const {
    return !(*this == rhs);
}

}

#endif
