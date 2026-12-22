(defun * (&rest items)
  (let ((item (car items))
    (n 1))
    (while items
      (set! n (mul n item))
      (set! items (cdr items))
      (set! item (car items)))))

(defun + (&rest items)
  (let ((item (car items))
    (n 0))
    (while items
      (set! n (add n item))
      (set! items (cdr items))
      (set! item (car items)))))

(defun - (&rest items)
  (let ((item (car items))
    (n 0))
    (while items
      (set! n (sub n item))
      (set! items (cdr items))
      (set! item (car items)))))
