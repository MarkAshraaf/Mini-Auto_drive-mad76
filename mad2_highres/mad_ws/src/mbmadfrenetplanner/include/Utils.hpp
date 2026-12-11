int matrix_indices_to_column_major_index(int nrows, int ncols, int row_index, int column_index){
    (void)ncols;
    return row_index + column_index*nrows;
}
