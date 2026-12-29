'use strict'

const required = new Map([
  ['commit-policy.yml', 'validate'],
  ['codeql.yml', 'Analyze C++']
])

function matches(pr, repository, run, number) {
  return pr.number === number && pr.state === 'open' && pr.draft === false &&
    pr.user?.login === 'jfheinrich' && pr.base?.repo?.id === repository.id &&
    pr.base.ref === 'main' && pr.head?.repo?.id === repository.id &&
    pr.head.ref === run.head_branch && pr.head.sha === run.head_sha
}

async function passed(github, repo, trigger, number, [file, name]) {
  const actions = github.rest.actions
  const {data} = await actions.listWorkflowRuns({
    ...repo, workflow_id: file, event: 'pull_request', head_sha: trigger.head_sha, per_page: 100
  })
  // Do not infer success from a similarly named check or an incomplete history.
  if (data.total_count !== data.workflow_runs.length) return false
  const current = data.workflow_runs.filter(run =>
    run.path === '.github/workflows/' + file && run.head_sha === trigger.head_sha &&
    run.head_repository?.id === trigger.repository.id && run.head_branch === trigger.head_branch &&
    run.pull_requests?.some(pr => pr.number === number && pr.head.sha === trigger.head_sha)
  ).sort((a, b) => b.id - a.id)[0]
  if (current?.status !== 'completed' || current.conclusion !== 'success') return false

  const result = await actions.listJobsForWorkflowRunAttempt({
    ...repo, run_id: current.id, attempt_number: current.run_attempt, per_page: 100
  })
  const jobs = result.data.jobs.filter(job => job.name === name)
  return result.data.total_count === result.data.jobs.length && jobs.length === 1 &&
    jobs[0].status === 'completed' && jobs[0].conclusion === 'success'
}

async function eligible(github, context) {
  const {repository, workflow_run: run} = context.payload
  if (run.event !== 'pull_request' || run.conclusion !== 'success' ||
      run.repository?.id !== repository.id || run.head_repository?.id !== repository.id ||
      ![...required.keys()].some(file => run.path === '.github/workflows/' + file) ||
      !run.head_branch || !/^[a-f0-9]{40}$/.test(run.head_sha) ||
      run.pull_requests?.length !== 1) return
  const number = run.pull_requests[0].number
  if (!Number.isSafeInteger(number) || number < 1) return
  const {data} = await github.rest.pulls.get({...context.repo, pull_number: number})
  if (!matches(data, repository, run, number)) return

  // Either workflow can finish last. Its completion triggers a fresh evaluation.
  for (const check of required) {
    if (!await passed(github, context.repo, run, number, check)) return
  }
  return number
}

async function approve(github, context, number) {
  const {repository, workflow_run: run} = context.payload
  const bot = 'jfheinrich-bot'
  const {data: actor} = await github.rest.users.getAuthenticated()
  if (actor.login !== bot) throw new Error('BOT_REVIEW_TOKEN does not belong to the review bot.')

  const target = {...context.repo, pull_number: number}
  const pulls = github.rest.pulls
  const reviews = await github.paginate(pulls.listReviews, {...target, per_page: 100})
  if (reviews.some(review => review.user.login === bot && review.commit_id === run.head_sha &&
      ['APPROVED', 'DISMISSED', 'CHANGES_REQUESTED'].includes(review.state))) return

  // Re-read the PR immediately before writing. Never transfer approval to a later push.
  const {data} = await pulls.get(target)
  if (!matches(data, repository, run, number)) return
  await pulls.createReview({
    ...target, commit_id: run.head_sha, event: 'APPROVE',
    body: 'Automated approval after Commit policy and CodeQL passed for this commit.'
  })
}

module.exports = {eligible, approve}
