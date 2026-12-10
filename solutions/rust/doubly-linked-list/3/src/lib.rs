mod pre_implemented;

use std::marker::PhantomData;
use std::ptr::NonNull;

#[derive(Clone, Copy)]
enum Dir {
    Front,
    Back,
}

type Link<T> = Option<NonNull<Node<T>>>;

struct Node<T> {
    element: T,
    next: Link<T>,
    prev: Link<T>,
}

/// Invariant: every `Link` reachable from `head`/`tail` is either `None` or
/// points to a valid live `Node<T>` allocated with `Box` and owned only by this
/// list. The list owns all nodes and is responsible for dropping them.
/// `head`/`tail` are `None` exactly when `len == 0`.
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

impl Dir {
    fn opposite(self) -> Self {
        match self {
            Dir::Front => Dir::Back,
            Dir::Back => Dir::Front,
        }
    }
}

impl<T> Node<T> {
    fn link(&self, dir: Dir) -> Link<T> {
        match dir {
            Dir::Front => self.prev,
            Dir::Back => self.next,
        }
    }

    fn link_mut(&mut self, dir: Dir) -> &mut Link<T> {
        match dir {
            Dir::Front => &mut self.prev,
            Dir::Back => &mut self.next,
        }
    }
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

    fn end_mut(&mut self, dir: Dir) -> &mut Link<T> {
        match dir {
            Dir::Front => &mut self.head,
            Dir::Back => &mut self.tail,
        }
    }
}

// the cursor is expected to act as if it is at the position of an element
// and it also has to work with and be able to insert into an empty list.
impl<T> Cursor<'_, T> {
    /// Take a mutable reference to the current element
    pub fn peek_mut(&mut self) -> Option<&mut T> {
        unsafe {
            let node = self.current?.as_mut();
            Some(&mut node.element)
        }
    }

    /// Move one position forward (towards the back) and
    /// return a reference to the new position
    pub fn next(&mut self) -> Option<&mut T> {
        self.step(Dir::Back)
    }

    /// Move one position backward (towards the front) and
    /// return a reference to the new position
    pub fn prev(&mut self) -> Option<&mut T> {
        self.step(Dir::Front)
    }

    /// Remove and return the element at the current position and move the cursor
    /// to the neighboring element that's closest to the back. This can be
    /// either the next or previous position.
    pub fn take(&mut self) -> Option<T> {
        let node_ptr = self.current?;
        //
        // SAFETY: `current` points to a live node allocated with `Box` and
        // owned by this list. It's unlinked below, so once `node` is dropped,
        // there are no remaining pointers to it, and it is freed exactly once.
        let node = unsafe { Box::from_raw(node_ptr.as_ptr()) };
        let prev = node.prev;
        let next = node.next;

        if let Some(mut prev_ptr) = prev {
            // SAFETY: `prev` is a live node owned by this list, distinct from `node`.
            unsafe { prev_ptr.as_mut().next = next };
        } else {
            self.list.head = next;
        }
        if let Some(mut next_ptr) = next {
            // SAFETY: `next` is a live node owned by this list, distinct from `node`.
            unsafe { next_ptr.as_mut().prev = prev };
        } else {
            self.list.tail = prev;
        }

        self.current = next.or(prev);
        self.list.len -= 1;
        Some(node.element)
    }

    pub fn insert_after(&mut self, element: T) {
        self.insert(element, Dir::Back);
    }

    pub fn insert_before(&mut self, element: T) {
        self.insert(element, Dir::Front);
    }

    fn step(&mut self, dir: Dir) -> Option<&mut T> {
        // SAFETY: `current` points to a live node owned by this list.
        let following = unsafe { self.current?.as_ref().link(dir) }?;
        self.current = Some(following);
        self.peek_mut()
    }

    fn insert(&mut self, element: T, dir: Dir) {
        let old_neighbor = self
            .current
            .and_then(|cur| unsafe { cur.as_ref().link(dir) });
        let mut node = Box::new(Node {
            element,
            next: None,
            prev: None,
        });
        *node.link_mut(dir) = old_neighbor;
        *node.link_mut(dir.opposite()) = self.current;
        let new = NonNull::from(Box::leak(node));

        if let Some(mut current) = self.current {
            unsafe {
                *current.as_mut().link_mut(dir) = Some(new);
            }
        } else {
            // empty list
            *self.list.end_mut(dir.opposite()) = Some(new);
            self.current = Some(new);
        }

        if let Some(mut old_neighbor) = old_neighbor {
            unsafe {
                *old_neighbor.as_mut().link_mut(dir.opposite()) = Some(new);
            }
        } else {
            *self.list.end_mut(dir) = Some(new);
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
        while self.pop_front().is_some() {}
    }
}

unsafe impl<T: Send> Send for LinkedList<T> {}
unsafe impl<T: Sync> Sync for LinkedList<T> {}
