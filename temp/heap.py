class Heap:
    def __init__(self, heap: list[int] = []):
        self.heap = heap
        self.heapify()

    def heapify(self):
        i = (len(self.heap) - 2) // 2

        while len(self.heap) > 1:
            lidx = 2 * i + 1
            ridx = 2 * i + 2

            if (
                ridx < len(self.heap)
                and self.heap[ridx] < self.heap[lidx]
                and self.heap[i] > self.heap[ridx]
            ):
                temp = self.heap[i]
                self.heap[i] = self.heap[ridx]
                self.heap[ridx] = temp

            elif self.heap[i] > self.heap[lidx]:
                temp = self.heap[i]
                self.heap[i] = self.heap[lidx]
                self.heap[lidx] = temp

            else:
                break

            i -= 1

    def insert(self, val: int):
        self.heap.append(val)
        self.heapify()

    def delete(self):
        # replace the top with last element and propagate it downwards
        if len(self.heap) < 2:
            self.heap = []
            return

        self.heap[0] = self.heap[-1]
        self.heap.pop()
        self.heapify()
