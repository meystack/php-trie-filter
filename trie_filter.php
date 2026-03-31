<?php

/**
 * trie_filter PHP extension stub for IDE autocomplete
 *
 * PHP 8.1+ version
 */

/**
 * Load a trie tree from a saved file
 *
 * @param string $dictFile Path to saved trie tree file
 * @return resource|null The trie tree handle or NULL on error
 */
function trie_filter_load(string $dictFile): mixed {}

/**
 * Create an empty trie tree
 *
 * @return resource|null The trie tree handle or NULL on error
 */
function trie_filter_new(): mixed {}

/**
 * Add a word to the trie tree
 *
 * @param resource $trieTree
 * @param string $keyword
 * @return bool true on success or false on error
 */
function trie_filter_store(mixed $trieTree, string $keyword): bool {}

/**
 * Delete a word from the trie tree
 *
 * @param resource $trieTree
 * @param string $keyword
 * @return bool true on success or false on error
 */
function trie_filter_delete(mixed $trieTree, string $keyword): bool {}

/**
 * Save trie tree to a file
 *
 * @param resource $trieTree
 * @param string $dictFile Path to save the trie tree file
 * @return bool true on success or false on error
 */
function trie_filter_save(mixed $trieTree, string $dictFile): bool {}

/**
 * Search for the first keyword match in content
 *
 * @param resource $trieTree
 * @param string $content
 * @return array [offset, length] or empty array if not found, false on error
 */
function trie_filter_search(mixed $trieTree, string $content): array|false {}

/**
 * Search for all keyword matches in content
 *
 * @param resource $trieTree
 * @param string $content
 * @return array Array of [offset, length] pairs, empty array if none found, false on error
 */
function trie_filter_search_all(mixed $trieTree, string $content): array|false {}

/**
 * Free trie tree resource
 *
 * @param resource $trieTree
 * @return bool true on success or false on error
 */
function trie_filter_free(mixed $trieTree): bool {}

/**
 * Load trie tree from binary string in memory
 *
 * @param string $dictBin Binary trie data
 * @return resource|null The trie tree handle or NULL on error
 */
function trie_filter_read(string $dictBin): mixed {}

/**
 * Export trie tree as binary string
 *
 * @param resource $trieTree
 * @return string|false Binary data or false on error
 */
function trie_filter_write(mixed $trieTree): string|false {}
