mod pre_implemented;

use std::marker::PhantomData;
use std::ptr::NonNull;

type Link<T> = Option<NonNull<Node<T>>>;

struct Node<T> {
    element: T,
    next: Link<T>,
    prev: Link<T>,
}

pub struct LinkedList<T> {
    head: Link<T>,
    tail: Link<T>,
    len: usize,
    // tell compiler we own Nodes and are responsible for dropping them
    _marker: PhantomData<Box<Node<T>>>,
}

pub struct Cursor<'a, T> {
    list: &'a mut LinkedList<T>,
    current: Link<T>, // None only when list is empty
}

pub struct Iter<'a, T> {
    next: Link<T>,
    _marker: PhantomData<&'a T>,
}

impl<T> LinkedList<T> {
    pub fn new() -> Self {
        Self {
            head: None,
            tail: None,
            len: 0,
            _marker: PhantomData,
        }
    }

    pub fn is_empty(&self) -> bool {
        self.len == 0
    }

    pub fn len(&self) -> usize {
        self.len
    }

    /// Return a cursor positioned on the front element
    pub fn cursor_front(&mut self) -> Cursor<'_, T> {
        let cur = self.head;
        Cursor {
            list: self,
            current: cur,
        }
    }

    /// Return a cursor positioned on the back element
    pub fn cursor_back(&mut self) -> Cursor<'_, T> {
        let cur = self.tail;
        Cursor {
            list: self,
            current: cur,
        }
    }

    /// Return an iterator that moves from front to back
    pub fn iter(&self) -> Iter<'_, T> {
        Iter {
            next: self.head,
            _marker: PhantomData,
        }
    }
}

// the cursor is expected to act as if it is at the position of an element
// and it also has to work with and be able to insert into an empty list.
impl<T> Cursor<'_, T> {
    /// Take a mutable reference to the current element
    pub fn peek_mut(&mut self) -> Option<&mut T> {
        if self.current.is_none() {
            return None;
        }
        unsafe {
            let node = self.current.unwrap().as_mut();
            Some(&mut node.element)
        }
    }

    /// Move one position forward (towards the back) and
    /// return a reference to the new position
    pub fn next(&mut self) -> Option<&mut T> {
        if self.current.is_none() {
            return None;
        }
        unsafe {
            let following = self.current.unwrap().as_ref().next;
            if following.is_none() {
                return None;
            }
            self.current = following;
            self.peek_mut()
        }
    }

    /// Move one position backward (towards the front) and
    /// return a reference to the new position
    pub fn prev(&mut self) -> Option<&mut T> {
        if self.current.is_none() {
            return None;
        }
        unsafe {
            let following = self.current.unwrap().as_ref().prev;
            if following.is_none() {
                return None;
            }
            self.current = following;
            self.peek_mut()
        }
    }

    /// Remove and return the element at the current position and move the cursor
    /// to the neighboring element that's closest to the back. This can be
    /// either the next or previous position.
    pub fn take(&mut self) -> Option<T> {
        if self.current.is_none() {
            return None;
        }
        unsafe {
            let node_ptr = self.current.unwrap();
            let node = Box::from_raw(node_ptr.as_ptr());
            let prev = node.prev;
            let next = node.next;

            if let Some(mut prev_ptr) = prev {
                prev_ptr.as_mut().next = next;
            } else {
                self.list.head = next;
            }
            if let Some(mut next_ptr) = next {
                next_ptr.as_mut().prev = prev;
            } else {
                self.list.tail = prev;
            }
            self.current = next.or(prev);
            self.list.len -= 1;
            Some(node.element)
        }
    }

    pub fn insert_after(&mut self, _element: T) {
        let new_node = Box::new(Node {
            element: _element,
            next: None,
            prev: None,
        });

        if self.current.is_none() {
            // If the list is empty, insert the new node as the only element
            let new_node_ptr = Some(NonNull::new(Box::into_raw(new_node)).unwrap());
            self.list.head = new_node_ptr;
            self.list.tail = new_node_ptr;
            self.current = new_node_ptr;
        } else {
            unsafe {
                let old_next = self.current.unwrap().as_ref().next;
                let new_node_ptr = Some(NonNull::new(Box::into_raw(new_node)).unwrap());
                new_node_ptr.unwrap().as_mut().prev = self.current;
                new_node_ptr.unwrap().as_mut().next = old_next;
                self.current.unwrap().as_mut().next = new_node_ptr;
                if old_next.is_some() {
                    old_next.unwrap().as_mut().prev = new_node_ptr;
                } else {
                    // If there was no next node, update the tail of the list
                    self.list.tail = new_node_ptr;
                }
            }
        }
        self.list.len += 1;
    }

    pub fn insert_before(&mut self, _element: T) {
        let new_node = Box::new(Node {
            element: _element,
            next: None,
            prev: None,
        });

        if self.current.is_none() {
            // If the list is empty, insert the new node as the only element
            let new_node_ptr = Some(NonNull::new(Box::into_raw(new_node)).unwrap());
            self.list.head = new_node_ptr;
            self.list.tail = new_node_ptr;
            self.current = new_node_ptr;
        } else {
            unsafe {
                let old_prev = self.current.unwrap().as_ref().prev;
                let new_node_ptr = Some(NonNull::new(Box::into_raw(new_node)).unwrap());
                new_node_ptr.unwrap().as_mut().next = self.current;
                new_node_ptr.unwrap().as_mut().prev = old_prev;
                self.current.unwrap().as_mut().prev = new_node_ptr;
                if old_prev.is_some() {
                    old_prev.unwrap().as_mut().next = new_node_ptr;
                } else {
                    // If there was no previous node, update the head of the list
                    self.list.head = new_node_ptr;
                }
            }
        }
        self.list.len += 1;
    }
}

impl<'a, T> Iterator for Iter<'a, T> {
    type Item = &'a T;

    fn next(&mut self) -> Option<&'a T> {
        let node_ptr = self.next?;
        unsafe {
            let node = node_ptr.as_ref();
            self.next = node.next;
            Some(&node.element)
        }
    }
}

impl<T> Drop for LinkedList<T> {
    fn drop(&mut self) {
        while let Some(_) = self.pop_front() {}
    }
}
