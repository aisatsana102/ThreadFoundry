#ifndef THREADGULAG_JOB_TYPES_HPP
#define THREADGULAG_JOB_TYPES_HPP

/*
 * Header that defines the type of jobs the threads workers will do.
*/
namespace ThreadGulag {
  enum class JobType {
    HASH,
    SORT,
    SIMULATE_DELAY,
    COMPRESS,
    MATRIX_MULTIPLICATION,
    REVERSE_STRING
  };
}

#endif
