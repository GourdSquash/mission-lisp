(defmacro defun (name parameters &rest body)
  `(define ,name (lambda ,@parameters ,@body)))

(defmacro while (condition &rest body)
  `(loop
    (if (not ,condition)
      (break)
      nil)
    (begin ,@body)))
