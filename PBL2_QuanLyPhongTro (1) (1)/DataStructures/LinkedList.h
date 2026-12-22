#ifndef LINKED_LIST_H
#define LINKED_LIST_H

template <class T> class LinkedList {
  public:
    struct Node {
        T data;
        Node *next;
        Node(const T &giaTri) : data(giaTri), next(0) {}
    };

  private:
    Node *head;
    Node *tail;
    int count;

  public:
    LinkedList() : head(0), tail(0), count(0) {}

    // Sao chep tung node, khong dung chung chuoi con tro next.
    LinkedList(const LinkedList &other) : head(0), tail(0), count(0) {
        const Node *nut = other.head;
        while (nut != 0) {
            add(nut->data);
            nut = nut->next;
        }
    }

    LinkedList &operator=(const LinkedList &other) {
        if (this != &other) {
            LinkedList banSao(other);
            swap(banSao);
        }
        return *this;
    }

    ~LinkedList() {
        clear();
    }

    void add(const T &giaTri) {
        Node *nut = new Node(giaTri);
        if (tail == 0) {
            head = nut;
        } else {
            tail->next = nut;
        }
        tail = nut;
        count++;
    }

    bool removeAt(int viTri) {
        if (viTri < 0 || viTri >= count)
            return false;
        Node *truoc = 0;
        Node *nut = head;
        for (int i = 0; i < viTri; i++) {
            truoc = nut;
            nut = nut->next;
        }
        if (truoc == 0)
            head = nut->next;
        else
            truoc->next = nut->next;
        if (nut == tail)
            tail = truoc;
        // Chi xoa node; neu T la con tro, ben so huu tu delete doi tuong.
        delete nut;
        count--;
        return true;
    }

    void clear() {
        while (head != 0) {
            Node *nut = head;
            head = head->next;
            delete nut;
        }
        tail = 0;
        count = 0;
    }

    void swap(LinkedList &other) {
        Node *nut = head;
        head = other.head;
        other.head = nut;
        nut = tail;
        tail = other.tail;
        other.tail = nut;
        int soLuong = count;
        count = other.count;
        other.count = soLuong;
    }

    Node *getHead() {
        return head;
    }
    const Node *getHead() const {
        return head;
    }
    int size() const {
        return count;
    }
};

// Template phai co phan cai dat trong .h de trinh bien dich tao dung kieu T.
#endif
