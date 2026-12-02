export module student;

export struct Student {
  int assigns, mt, final;
  float computeGrade() const;
  explicit Student(int assigns = 0, int mt = 0, int final = 0);
  Student(const Student &other);

  inline static int numInstances = 0;
  static void printNumInstances();
};
