(defmacro while (condition &rest body)
  `(loop
    (if (not ,condition)
      (break)
      nil)
    (begin ,@body)))
